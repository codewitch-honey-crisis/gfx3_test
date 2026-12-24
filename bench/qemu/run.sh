#!/bin/sh
# Counts instructions for either bench as Cortex-M7 code (gcc -O2, as on a Teensy 4.1),
# in QEMU: no board, and the same numbers every time. It has no caches, wait states or
# dual issue, so it says what the code costs, not how long a board takes.
#
#   apt-get install gcc-arm-none-eabi libnewlib-arm-none-eabi libstdc++-arm-none-eabi-newlib qemu-system-arm
#   bench/qemu/run.sh [bench|espmon] [filter]       then: collate.py build/<bench>_gfx2.csv build/<bench>_gfx3.csv
#   GFX3_ONLY=1 leaves gfx 2.x out. OUT=dir puts the results there.
#
# It takes the dependencies ../build fetched: configure and build ../ once first.
set -e
here=$(cd "$(dirname "$0")" && pwd)
which=${1:-bench}
filter=${2:-}
root=$here/../..
build=$here/build
out=${OUT:-$build}
mkdir -p "$build" "$out"
arch="-mcpu=cortex-m7 -mthumb -mfloat-abi=hard -mfpu=fpv5-d16"
opt="-O2 -ffunction-sections -fdata-sections -fno-exceptions -fno-unwind-tables -fno-threadsafe-statics -w ${EXTRA:-}"
if [ "$which" = espmon ]; then
    inc2="-I$root/espmon_bench/gfx2 -I$root/espmon_bench/common"
    inc3="-I$root/espmon_bench/gfx3/src -I$root/espmon_bench/common"
else
    inc2="-I$root/bench/src"
    inc3="-I$root/bench/gfx3/src"
fi
# lib obj-dir flags sources...: compiles what's newer than its object
objects() {
    dir=$1; flags=$2; shift 2
    mkdir -p "$dir"
    for f in "$@"; do
        o=$dir/$(basename "$f").o
        if [ ! -f "$o" ] || [ -n "$(find "$f" $deps -newer "$o" -name '*.[chp]*' 2>/dev/null | head -1)" ]; then
            case $f in *.c) cc=arm-none-eabi-gcc; std=-std=gnu11;; *) cc=arm-none-eabi-g++; std="-std=gnu++17 -fno-rtti";; esac
            echo "$cc $std $arch $opt $flags -c '$f' -o '$o'"
        fi
    done | xargs -r -P "$(nproc)" -I{} sh -c '{} || exit 255'
}
run() {
    lib=$1; flags=$2; objs=$3
    arm-none-eabi-g++ -std=gnu++17 -fno-rtti $arch $opt $flags -c "$here/main.cpp" -o "$build/${which}_$lib.o"
    arm-none-eabi-g++ $arch --specs=rdimon.specs -nostartfiles -Wl,--gc-sections -T "$here/mps2.ld" "$build/${which}_$lib.o" $objs -lrdimon -o "$build/${which}_$lib.elf"
    printf '%s\n' "$filter" > "$build/filter.txt"
    (cd "$build" && qemu-system-arm -M mps2-an500 -icount shift=0 -display none -monitor none -serial none -semihosting-config enable=on,target=native -kernel "${which}_$lib.elf") > "$out/${which}_$lib.csv"
}
dep2=$root/bench/build/_deps
dep3=$root/bench/build/gfx3/_deps
if [ -z "$GFX3_ONLY" ]; then
    flags="-I$dep2/htcw_gfx2-src/src -I$dep2/htcw_io-src/src -I$dep2/htcw_bits-src -I$dep2/htcw_data-src -I$dep2/htcw_ml-src/src"
    deps=
    objects "$build/gfx2" "$flags" "$dep2"/htcw_gfx2-src/src/source/*.cpp "$dep2"/htcw_gfx2-src/src/source/*.c "$dep2"/htcw_io-src/src/source/*.cpp "$dep2"/htcw_ml-src/src/source/*.cpp
    run gfx2 "$inc2 -I$root/bench/common $flags" "$build/gfx2/*.o"
fi
flags="-I$root/gfx/src -I$dep3/htcw_io-src/src -I$dep3/htcw_bits-src -I$dep3/htcw_ml-src/src"
deps=$root/gfx/src
objects "$build/gfx3" "$flags" "$root"/gfx/src/source/*.cpp "$dep3"/htcw_*-src/src/source/*.cpp
run gfx3 "$inc3 -I$root/bench/common $flags" "$build/gfx3/*.o"
