#!/bin/sh
# Counts instructions as Cortex-M7 code (gcc -O2, as on a Teensy 4.1) in QEMU: no board, and
# the same numbers every time. See ../bench/qemu/run.sh for what it needs.
#   LVGL_DIR=<LVGL 9.6.1 source> DEPS=<a gfx3 build's _deps folder> ./qemu.sh > qemu.log
set -e
here=$(cd "$(dirname "$0")" && pwd)
b=$here/build/qemu
mkdir -p "$b/lv" "$b/gfx"
arch="-mcpu=cortex-m7 -mthumb -mfloat-abi=hard -mfpu=fpv5-d16"
opt="-O2 -ffunction-sections -fdata-sections -w -DBENCH_QEMU -DLV_CONF_INCLUDE_SIMPLE ${EXTRA:-}"
inc="-I$here/include -I$here/../bench/common -I$here/../gfx/src -I$DEPS/htcw_io-src/src -I$DEPS/htcw_bits-src -I$DEPS/htcw_ml-src/src -I$LVGL_DIR"
cxx="-std=gnu++17 -fno-rtti -fno-exceptions -fno-unwind-tables -fno-threadsafe-statics"
n=0
compile() {  # dir compiler flags; sources on stdin
    while read -r f; do n=$((n + 1)); echo "$2 $arch $opt $3 $inc -c '$f' -o '$1/$n.o'"; done | xargs -P "$(nproc)" -I{} sh -c '{} || exit 255'
}
rm -f "$b"/lv/*.o "$b"/gfx/*.o
find "$LVGL_DIR/src" -name '*.c' | compile "$b/lv" arm-none-eabi-gcc -std=gnu11
ls "$here"/../gfx/src/source/*.cpp "$DEPS"/htcw_*-src/src/source/*.cpp | compile "$b/gfx" arm-none-eabi-g++ "$cxx"
for f in main_qemu draw_lvgl draw_gfx3; do arm-none-eabi-g++ $arch $opt $cxx $inc -c "$here/src/$f.cpp" -o "$b/$f.o"; done
arm-none-eabi-gcc $arch $opt -std=gnu11 $inc -c "$here/src/noto_sans_bold_15_lv.c" -o "$b/font.o"
arm-none-eabi-g++ $arch --specs=rdimon.specs -nostartfiles -Wl,--gc-sections -T "$here/../bench/qemu/mps2.ld" "$b"/*.o "$b"/lv/*.o "$b"/gfx/*.o -lrdimon -o "$b/cmp.elf"
qemu-system-arm -M mps2-an500 -icount shift=0 -display none -monitor none -serial none -semihosting-config enable=on,target=native -kernel "$b/cmp.elf"
