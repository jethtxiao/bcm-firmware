#!/usr/bin/env bash
#
# Cross-compile the BCM81724 (Millenio) PHY SDK reference apps for the m300
# (big-endian MIPS) host.
#
# Toolchain: Bootlin mips32 glibc (big-endian, o32 ABI) -- a public substitute
# for the proprietary mips-gcc472-qfbc216. Binaries are STATICALLY linked so
# they do not depend on m300's (older) glibc at runtime.
#
# Usage:
#   ./build_m300.sh                      # uses TOOLCHAIN default below
#   TOOLCHAIN=/path/to/other ./build_m300.sh
#
# Deliverable: statically linked MIPS ELF executables in
#   PLP_MILLENIO_5_6/MILN_5_6/millenio_reference_app/bin/
# Copy these onto m300's filesystem and run them.
#
set -euo pipefail

# --- Toolchain -------------------------------------------------------------
TOOLCHAIN="${TOOLCHAIN:-/home/jxiao/x-tools/mips32--glibc--stable-2020.02-2}"
XPREFIX="${XPREFIX:-mips-linux-gnu-}"
XBIN="$TOOLCHAIN/bin"
CC="$XBIN/${XPREFIX}gcc"
AR="$XBIN/${XPREFIX}ar"

[ -x "$CC" ] || { echo "ERROR: cross gcc not found/executable: $CC" >&2; exit 1; }
[ -x "$AR" ] || { echo "ERROR: cross ar  not found/executable: $AR" >&2; exit 1; }
export PATH="$XBIN:$PATH"
echo "Using CC=$CC  ($($CC -dumpmachine), $($CC -dumpversion))"

# --- Paths -----------------------------------------------------------------
ROOT="$(cd "$(dirname "$0")" && pwd)"
EPDM_HOME="$ROOT/EPDM_4_4_0/epdm_4_4_0"
MILN="$ROOT/PLP_MILLENIO_5_6/MILN_5_6"

MAKE_XC=(CC="$CC" AR="$AR")

# --- Stage 1: EPDM library (libepdm.a) ------------------------------------
# Millenio support (-DPLP_MILLENIO_SUPPORT) is already enabled in this Makefile.
echo "=== Stage 1: libepdm.a ==="
# The vendor EPDM Makefile uses $(PWD), which GNU make does not rewrite for
# `make -C`.  Pass it explicitly so objects/libepdm.a stay in EPDM_HOME rather
# than leaking into the directory from which this script was invoked.
make -C "$EPDM_HOME" PWD="$EPDM_HOME" "${MAKE_XC[@]}" clean
make -C "$EPDM_HOME" PWD="$EPDM_HOME" "${MAKE_XC[@]}"

# --- Stage 2: phymod ePIL library (libphymodepil.a) -----------------------
echo "=== Stage 2: libphymodepil.a ==="
make -C "$MILN" "${MAKE_XC[@]}" clean
make -C "$MILN" "${MAKE_XC[@]}"

# --- Stage 3: reference-app binaries (STATIC) -----------------------------
# Appending -static to CC forces a fully static link (no runtime glibc dep on
# the target). EPDM_HOME lets the app find epdm.h and libepdm.a.
echo "=== Stage 3: reference app bin/ (static) ==="
make -C "$MILN/millenio_reference_app" CC="$CC" EPDM_HOME="$EPDM_HOME" clean
make -C "$MILN/millenio_reference_app" CC="$CC -static" EPDM_HOME="$EPDM_HOME"

echo "=== Done. Binaries: ==="
ls -l "$MILN/millenio_reference_app/bin"
file "$MILN/millenio_reference_app/bin/"* 2>/dev/null || true
