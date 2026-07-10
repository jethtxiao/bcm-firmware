# BCM81724 / P400 staged bring-up

The application always configures the same 400G forward-gearbox port:

- FPGA-facing line side: 16 lanes at 26.5625G NRZ, mask `0xFFFF`.
- Module-facing system side: 8 lanes at 53.125G PAM4, mask `0xFF`.
- `phy_mode_reverse=0`, verified by raw register `0x1E.B1C3 == 0`.
- No FEC termination inside the 81724; FPGA KP4/FEC data passes transparently.

The 8-lane side is not 8x25G in this mode. It is 8x53.125G PAM4. The executable
refuses other stage numbers so the physical test point is unambiguous.

## Build and identity

Build with the M300 big-endian MIPS toolchain:

```sh
TOOLCHAIN=/path/to/mips32-toolchain ./build_m300.sh
```

Deploy `millenio_reference_app_81724_forward_loopback`. At startup, preserve
the application version, Git revision (including `-dirty`), build timestamp,
PLP driver version, silicon revision, firmware version, and firmware CRC in the
bench log. For stage 3, both boards must report identical application Git/build,
driver, firmware, polarity, and mode readbacks before traffic is enabled.

The SDK copy in this repository does not contain the real M300 MDIO backend.
Replace the unavailable non-FTDI functions in `millenio_common.c` with the M300
open/read/write/close implementation before deployment.

## Stage 1: FPGA-facing direct loop

Run independently on each board:

```sh
./millenio_reference_app_81724_forward_loopback 1 2 boardA | tee stage1-boardA.log
```

The application clears all loops, enables line-side Remote PMD loopback on all
16 lanes, and forces the FPGA-facing transmitter unsquelched. This is the path:

```text
FPGA TX -> 81724 16-lane RX -> R-loop -> 81724 16-lane TX -> FPGA RX
```

After the application changes the loop, pulse FPGA `gt_reset_all` before
checking locks or packets. GT CDR/EQ adaptation can otherwise run on stale loop
state and produce misleading lock flaps.

PHY readiness requires `reverse_reg=0x0000`, `line_pmd_lock=0xffff`, line R-loop
enabled, and the other three loop types disabled. FPGA PASS additionally requires
all block/AM/deskew locks, packet receive count increasing, no sequence gaps,
payload/length/BIP errors zero, and sticky lock-loss/overflow state zero.

This stage bypasses the gearbox. Do not claim gearbox validation from stage 1.
If a lane persistently has FPGA `block_lock=1` but `am_lock=0`, invert that
lane's FPGA RXPOLARITY and reset/retest; this is the expected P/N-inversion
signature because the block header check is inversion-invariant but the AM is not.

## Stage 2: deep gearbox loop

After stage 1 passes on the board, restart in stage 2:

```sh
./millenio_reference_app_81724_forward_loopback 2 2 boardA | tee stage2-boardA.log
```

The application clears stage 1 and enables system-side Digital PMD loopback on
all eight PAM4 lanes:

```text
FPGA 16xNRZ TX -> forward gearbox -> 8xPAM4 TX -> G-loop ->
8xPAM4 RX -> reverse gearbox -> FPGA 16xNRZ RX
```

Pulse FPGA `gt_reset_all` after the loop change. As an authenticity check, pull
the QSFP-DD/cable for 30 seconds: FPGA locks must survive because stage 2 closes
the loop internally. If locks drop, the received stream was coming through the
module rather than from the requested G-loop.

With idle-only FPGA traffic, all 16 lanes are bit-identical and a valid PAM4
line-side eye may show only two outer levels. Enable the FPGA packet generator
before judging PAM4 four-level occupancy or equalizer behavior.

PHY readiness requires both `line_pmd_lock=0xffff` and
`system_pmd_lock=0xff`, system G-loop enabled, and the other loops disabled.
Use the same FPGA packet/counter PASS criteria as stage 1. Record the FPGA lane
map; a non-identity map is allowed here because this stage measures the 2:1 bit
mux pairing.

## Stage 3: two-board interflow

Only start after both boards independently pass stages 1 and 2. Connect the
module/cable path, load the identical FPGA bitstream on both boards, and start
stage 3 on both:

```sh
./millenio_reference_app_81724_forward_loopback 3 2 boardA | tee stage3-boardA.log
./millenio_reference_app_81724_forward_loopback 3 2 boardB | tee stage3-boardB.log
```

Stage 3 clears all loopbacks. PHY readiness requires all 16 FPGA-side and all
eight module-side PMD locks on each board. Compare both startup identity blocks
before enabling FPGA packet traffic. PASS requires bidirectional packet counters
increasing on both boards with no sequence gaps, data errors, BIP errors, sticky
lock loss, map-invalid indication, or RX overflow.

## Automatic failure evidence

Every monitor line contains both link states, both PMD-lock masks, raw reverse
mode, and all four loop states. The program automatically emits a detailed dump
when:

- orientation or the selected loopback invariant changes;
- a per-lane loopback audit fails;
- locks remain incomplete for ten polls; or
- locks disappear after readiness was reached.

The detailed dump includes mode and polarity readback, aggregate link, PMD lock
and TX/RX lane controls for every lane, all four loop types per lane, and the
Broadcom L1/L2/L3 PHY dump on both sides. It also classifies missing lock masks,
the FPGA inversion signature, expected stage-1 module-side LOS, and likely
module/cable failures. Keep the FPGA statistics dump from the
same timestamp: the BCM81724 retiming bit-mux has no Ethernet packet counters,
so packet-level failure localization must use FPGA counters.
