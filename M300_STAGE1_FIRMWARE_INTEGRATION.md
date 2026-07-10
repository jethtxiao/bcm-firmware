# M300 firmware integration: BCM81724 stage-1 direct loopback

## 1. Purpose and limits

This guide describes how to integrate the BCM81724 stage-1 setup into the real
M300 flashable firmware image. Stage 1 configures the P400_RED datapath as a
400G forward gearbox and then closes a direct loop on the FPGA-facing pins:

```text
FPGA TX
  -> BCM81724 physical L0-L15 RX (16 x 26.5625G NRZ)
  -> Remote PMD loopback (RX -> TX)
  -> BCM81724 physical L0-L15 TX
  -> FPGA RX
```

Stage 1 proves the FPGA-to-BCM81724 16-lane electrical path. It deliberately
bypasses the 16-to-8 gearbox and module-facing PAM4 path.

This repository contains the Broadcom EPDM/PLP sources and a reference
user-space `main()`. It does **not** contain the real M300 boot source, linker
script, flash map, native MDIO driver, FPGA reset driver, or image packer. Those
must come from the M300 firmware project.

Do not flash the reference-app ELF as an M300 firmware image.

## 2. Files to reuse and files to replace

Reuse these components:

- `EPDM_4_4_0/epdm_4_4_0`: generic EPDM dispatcher and public API.
- `PLP_MILLENIO_5_6/MILN_5_6`: Millenio/BCM81724 PLP implementation and
  embedded BCM81724 microcode.
- `millenio_reference_app_81724_forward_loopback.c`: reviewed API sequence and
  diagnostics to extract into a firmware module.

Do not use `millenio_common.c` unchanged. Its non-FTDI path returns
`BCM_PM_IF_UNAVAIL`. Replace it with native M300 functions:

```c
int m300_mdio_init(void);
int m300_mdio_read(void *context, unsigned int phy_addr,
                   unsigned int reg_addr, unsigned int *data);
int m300_mdio_write(void *context, unsigned int phy_addr,
                    unsigned int reg_addr, unsigned int data);
void m300_delay_ms(unsigned int milliseconds);
void m300_log(const char *format, ...);
void m300_fpga_gt_reset_all(void);
```

The MDIO callbacks must support Clause 45 transactions. The PLP callback uses a
flat register address whose device address is in bits `[20:16]` and register
number is in bits `[15:0]`. Preserve the Broadcom callback's flag bits rather
than truncating `reg_addr` before decoding the requested transaction.

## 3. Recommended firmware module boundary

Move the reusable logic out of the reference `main()` into two new files in the
M300 firmware tree:

```text
drivers/phy/bcm81724_stage1.c
drivers/phy/bcm81724_stage1.h
```

Suggested public interface:

```c
typedef struct {
    void *mdio_context;
    unsigned int phy_addr;
} bcm81724_board_config_t;

int bcm81724_stage1_init(const bcm81724_board_config_t *config);
int bcm81724_stage1_poll(void);
void bcm81724_stage1_dump(const char *reason);
```

Keep `bcm_plp_access_t` and other Broadcom types private to the implementation.
The M300 board startup code should not need to understand EPDM internals.

## 4. Call from the real M300 firmware top

Locate the M300 entry that runs after clocks, console, memory and MDIO hardware
are ready but before FPGA packet traffic is enabled. Typical names are
`board_init()`, `platform_init()`, `network_init()` or an RTOS startup task.

Call stage 1 as follows:

```c
#include "bcm81724_stage1.h"

static int m300_network_hardware_init(void)
{
    bcm81724_board_config_t config;
    int rv;

    rv = m300_mdio_init();
    if (rv != 0) {
        m300_log("BCM81724: MDIO init failed rv=%d\n", rv);
        return rv;
    }

    config.mdio_context = m300_get_mdio_context();
    config.phy_addr = M300_BCM81724_MDIO_ADDR;

    rv = bcm81724_stage1_init(&config);
    if (rv != 0) {
        bcm81724_stage1_dump("stage-1 init failed");
        return rv;
    }

    /* Mandatory after the BCM81724 loopback state changes. */
    m300_fpga_gt_reset_all();

    m300_log("BCM81724: stage 1 configured; FPGA traffic may start\n");
    return 0;
}
```

If the FPGA reset is controlled by a different processor, assert an inter-CPU
event or hardware mailbox here and do not declare stage 1 ready until the reset
acknowledgement returns.

## 5. Exact `bcm81724_stage1_init()` sequence

Every Broadcom structure must be zero-initialized. Check every API return code.
Do not continue after orientation, mode or loopback readback fails.

### 5.1 Create PHY access

```c
static char device_name[] = "millenio";
static bcm_plp_access_t phy;

memset(&phy, 0, sizeof(phy));
phy.platform_ctxt = config->mdio_context;
phy.phy_addr = config->phy_addr;
```

### 5.2 Load BCM81724 firmware in forward orientation

```c
bcm_plp_firmware_load_type_t load;
bcm_plp_millenio_fw_init_params_t fw_params;

memset(&load, 0, sizeof(load));
memset(&fw_params, 0, sizeof(fw_params));

load.firmware_load_method = bcmpmFirmwareLoadMethodInternal;
load.force_load_method = bcmpmFirmwareLoadForce;
fw_params.avs_enable = 0;
fw_params.phy_mode_reverse = 0;
load.fw_init_params = &fw_params;

rv = bcm_plp_init_fw_bcast(device_name, phy,
                           m300_mdio_read, m300_mdio_write,
                           &load, bcmpmFirmwareBroadcastNone);
if (rv != 0) {
    return rv;
}
```

Do not call generic `bcm_plp_init`; its Millenio dispatch entry is unavailable.

### 5.3 Raw-verify orientation before side-targeted calls

```c
unsigned int reverse_reg = 0xffffffff;

phy.if_side = BCM_LINE_SIDE;
phy.lane_map = 1;
phy.flags = 0;

rv = bcm_plp_reg_value_get(device_name, phy,
                           0x1e, 0x1eb1c3, &reverse_reg);
if (rv != 0 || reverse_reg != 0) {
    m300_log("BCM81724: bad orientation rv=%d reg=0x%04x\n",
             rv, reverse_reg & 0xffff);
    return rv != 0 ? rv : -1;
}
```

Do not use `bcm_plp_fw_init_params_get` for this check: its byte-sized field can
hide the observed `0xE000` failure.

### 5.4 Configure the system/module side first

This first call writes the 8-lane scratch configuration used by the second
call:

```c
bcm_plp_millenio_device_aux_modes_t aux;

memset(&aux, 0, sizeof(aux));
phy.if_side = BCM_SYSTEM_SIDE;       /* reverse=0: 8-lane module side */
phy.lane_map = 0x00ff;
phy.flags = 0;

aux.lane_data_rate = bcmpLplaneDataRate_53P125G;
aux.modulation_mode = bcmplpModulationPAM4;
aux.fec_mode_sel = bcmplpNoFEC;

rv = bcm_plp_mode_config_set(device_name, phy, 400000,
                             bcm_pm_InterfaceCR,
                             bcm_pm_RefClk156Mhz, 0, &aux);
if (rv != 0) {
    return rv;
}
```

Use the module's actual media type instead of `InterfaceCR` if the production
board requires an optical-media setting. The media type does not change the
400G port-map selection, but it may change equalization defaults.

### 5.5 Configure the FPGA side second

```c
phy.if_side = BCM_LINE_SIDE;         /* reverse=0: 16-lane FPGA side */
phy.lane_map = 0xffff;
phy.flags = 0;

aux.lane_data_rate = bcmpLplaneDataRate_26P5625G;
aux.modulation_mode = bcmplpModulationNRZ;
aux.fec_mode_sel = bcmplpNoFEC;

rv = bcm_plp_mode_config_set(device_name, phy, 400000,
                             bcm_pm_InterfaceAUI_C2C,
                             bcm_pm_RefClk156Mhz, 0, &aux);
if (rv != 0) {
    return rv;
}
```

This system-then-line pair selects the 400G forward-gearbox port-map row for
16 x 26.5625G NRZ to 8 x 53.125G PAM4. Keep `NoFEC` on both calls; the
BCM81724 transparently retimes the FPGA FEC stream and does not terminate FEC.

### 5.6 Apply and read back board polarity

The current reference configuration uses:

```c
phy.if_side = BCM_LINE_SIDE;
phy.lane_map = 0xffff;
rv = bcm_plp_polarity_set(device_name, phy, 0x8f0f, 0x44ff);

phy.if_side = BCM_SYSTEM_SIDE;
phy.lane_map = 0x00ff;
rv = bcm_plp_polarity_set(device_name, phy, 0x00fc, 0x0000);
```

These masks must be confirmed against the production P400_RED routing. Read
both masks back with `bcm_plp_polarity_get` and abort on disagreement. Do not
silently substitute masks from a Broadcom evaluation board.

### 5.7 Clear every prior loopback

For each pair below, use the full mask for that side and call
`bcm_plp_loopback_set(..., enable=0)`:

| Side | Lane mask | Loop mode |
|---|---:|---:|
| `BCM_LINE_SIDE` | `0xFFFF` | `bcmplpLpbkModeDigitalLoopback` |
| `BCM_LINE_SIDE` | `0xFFFF` | `bcmplpLpbkModeRemoteLoopback` |
| `BCM_SYSTEM_SIDE` | `0xFF` | `bcmplpLpbkModeDigitalLoopback` |
| `BCM_SYSTEM_SIDE` | `0xFF` | `bcmplpLpbkModeRemoteLoopback` |

Never enable multiple loop types simultaneously.

### 5.8 Enable only the stage-1 loop

```c
phy.if_side = BCM_LINE_SIDE;
phy.lane_map = 0xffff;
phy.flags = 0;

rv = bcm_plp_loopback_set(device_name, phy,
                          bcmplpLpbkModeRemoteLoopback, 1);
if (rv != 0) {
    return rv;
}

/* Prevent a dark module from cross-squelching the FPGA-facing TX. */
rv = bcm_plp_tx_lane_control_set(device_name, phy, bcmpmTxSquelchOff);
if (rv != 0) {
    return rv;
}
```

### 5.9 Audit loopback lane by lane

For every one-hot lane mask, call `bcm_plp_loopback_get` for Digital and Remote
mode on both sides. The only accepted result is:

```text
line/FPGA Digital mask = 0x0000
line/FPGA Remote  mask = 0xffff
system     Digital mask = 0x0000
system     Remote  mask = 0x0000
```

The getter can report only the first valid lane for a multi-lane mask, so a
one-hot audit is required to prove all 16 loop bits were set.

### 5.10 Request FPGA GT reset

Only after the loop audit passes, pulse `gt_reset_all`. Do not start FPGA lock
or packet qualification using GT adaptation state left over from a previous
loop configuration.

## 6. Runtime stage-1 monitor

Poll every one or two seconds without changing traffic:

- raw register `0x1E.B1C3`, expected `0x0000`;
- line-side aggregate link status;
- `bcm_plp_rx_pmd_lock_get` with each of the 16 one-hot lane masks;
- all four loopback modes, periodically using a full one-hot audit;
- line-side TX lane control, expected not squelched;
- firmware version/CRC and application build ID at startup.

Expected PHY-level state:

```text
reverse_reg=0x0000
line_pmd_lock=0xffff
loops={line_g:0,line_r:1,system_g:0,system_r:0}
```

The system/module PMD lock is not required in stage 1.

If line PMD lock is missing, print the missing-lane bitmap and check FPGA TX,
GT reset, refclock, per-lane P/N polarity and one-hot PRBS31. If all line PMD
locks are present but FPGA packet reception fails, inspect FPGA block lock, AM
lock, deskew and packet counters. `block_lock=1` with `am_lock=0` on one lane is
the characteristic inversion signature.

For unexpected results, dump both sides using:

```c
phy.flags = BCM_PLP_INTERNAL_DUMP |
            BCM_PLP_INTERNAL_DUMP_L1 |
            BCM_PLP_INTERNAL_DUMP_L2 |
            BCM_PLP_INTERNAL_DUMP_L3;
bcm_plp_phy_status_dump(device_name, phy);
```

## 7. Integrating EPDM and PLP into the M300 firmware build

### 7.1 Match the existing firmware ABI

Use the M300 firmware's existing compiler and flags. All objects linked into the
image must agree on:

- big-endian MIPS architecture and ISA revision;
- o32/n32 ABI;
- soft-float versus hard-float;
- position-independent versus fixed-address code;
- RTOS/bare-metal C library and thread model;
- structure packing and integer widths.

Do not link the Bootlin glibc reference libraries into a bare-metal or RTOS
image. Build EPDM/PLP with the same compiler, C library headers and ABI flags as
the rest of the production firmware.

### 7.2 Add the libraries

There are two supported approaches:

1. Import the EPDM/PLP source lists into the M300 firmware build and archive
   them with the firmware's normal `AR` tool.
2. Invoke the supplied EPDM/PLP Makefiles with the production `CC`, `AR`, ABI
   flags and platform configuration, then link `libepdm.a` and
   `libphymodepil.a` into the firmware.

The final link must retain the Millenio dispatcher. Because EPDM dispatch uses
weak symbols and a dispatch table, static-link garbage collection can discard
required objects. Either link both archives under whole-archive scope or add
explicit keep rules:

```make
LDFLAGS += -Wl,--whole-archive
LDLIBS  += path/to/libphymodepil.a path/to/libepdm.a
LDFLAGS += -Wl,--no-whole-archive
```

If the image linker script uses section garbage collection, verify that the
Millenio dispatch table and embedded firmware arrays are present in the link
map.

### 7.3 Provide platform services

Review the PLP platform configuration and map its dependencies to M300 firmware
services:

- `printf`/diagnostic output -> M300 console logger;
- allocation/free -> firmware heap or a startup-only static allocator;
- `memset`, `memcpy`, string operations -> firmware C library;
- microsecond/millisecond delay -> hardware timer or RTOS delay;
- mutex take/give -> RTOS mutex, interrupt-safe lock, or a documented
  single-threaded startup implementation;
- MDIO read/write -> native Clause 45 controller driver.

Do not retain POSIX dependencies such as `pthread`, `signal`, `sleep`,
`localtime`, `-ldl` or `-lrt` in a genuine firmware image. Those exist only in
the reference application wrapper.

### 7.4 Compile-time stage selection

For a dedicated stage-1 image, avoid command-line arguments:

```c
#define BCM81724_BOOT_STAGE BCM81724_STAGE_FPGA_DIRECT_LOOP
```

The M300 startup code should call stage 1 unconditionally. If later firmware
must support stages 1/2/3 in one image, read the stage from a validated boot
configuration field, service command, DIP switch or persistent configuration;
do not infer it from link state.

## 8. Produce the flashable image

Use the existing M300 image rule. Do not invent load or entry addresses.

### U-Boot `uImage`

If the production firmware build already creates a U-Boot image, add the new
objects/libraries to its linked ELF and rerun its existing `mkimage` rule. The
rule must retain the board's established architecture, OS/type/compression,
load address, entry point, image name, checksum and signing settings.

Conceptually only:

```sh
${CROSS_COMPILE}objcopy -O binary m300-firmware.elf m300-firmware.bin
mkimage <existing-M300-options> -d m300-firmware.bin m300-firmware.uImage
```

### Root filesystem image

If M300 actually boots embedded Linux and the PHY setup is a boot service,
install the target executable/library into the rootfs staging directory and add
it to the existing init/system service. Rebuild the existing squashfs, UBIFS,
JFFS2 or initramfs image. In this design it remains a Linux process even though
it is delivered inside a flashable firmware bundle.

### Raw bare-metal/RTOS image

Link with the production linker script, verify reset vector and section
addresses in the map file, convert with the production `objcopy` rule, then run
the established M300 header, checksum, padding, signing and flash-packaging
tools. A plain `objcopy -O binary` result is not necessarily flashable.

## 9. Pre-flash verification

Before programming hardware:

```text
[ ] Image CPU is big-endian MIPS with the production ABI.
[ ] Reset vector, load address and entry point match the known-good image.
[ ] Link map contains bcm_plp_init_fw_bcast and the Millenio dispatcher.
[ ] Link map contains the BCM81724 embedded firmware arrays.
[ ] Native M300 MDIO callbacks are linked; no BCM_PM_IF_UNAVAIL stubs remain.
[ ] Stage is compiled/configured as FPGA_DIRECT_LOOP.
[ ] FPGA gt_reset_all hook is connected or handshaked.
[ ] Firmware image header/checksum/signature passes the existing verifier.
[ ] A recovery image and known-good flash procedure are available.
```

After boot, retain the complete console log containing application/source build
ID, silicon revision, BCM81724 firmware version/CRC, raw orientation, both mode
readbacks, polarity readbacks and the per-lane loop audit.

## 10. Stage-1 acceptance criteria

BCM81724/M300 firmware PASS:

```text
raw 0x1E.B1C3             = 0x0000
line rate/modulation      = 26.5625G NRZ, mask 0xffff
system rate/modulation    = 53.125G PAM4, mask 0xff
line Remote loop mask     = 0xffff
all other loop masks      = 0
line PMD lock mask         = 0xffff while FPGA transmits
FPGA-facing TX             = not squelched
all API return values      = 0
```

End-to-end stage-1 PASS additionally requires the FPGA tester to report all
block and AM locks, deskew lock, increasing RX packet count, and zero sequence,
payload, length, BIP, sticky lock-loss and overflow errors.
