#!/usr/bin/env python3
"""Makes a table of LVGL against gfx3 for each target, from saved monitor logs.

Ratios are LVGL's time over gfx3's: above 1 means gfx3 is faster, below 1 that LVGL is.

usage: collate.py LOG... [-o results.md]"""
import argparse
import math
import os
import sys

sys.dont_write_bytecode = True
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "../bench"))
from collate import fmt_ns, fmt_ram, read_rows  # noqa: E402

GROUPS = {
    "strip": "Small shapes, whole, in a 320x48 strip",
    "strips": "Big shapes over a 320x240 screen, in 5 strips of 48 rows",
    "corner": "Big shapes through a 48x48 window at their corner",
    "middle": "Big shapes through a 48x48 window inside them",
    "scroll": "A frame of a moving list, over a 320x240 screen in 5 strips of 48 rows: the drawing alone",
    "scroll-screen": "A frame of a moving list into a whole 320x240 bitmap",
    "screen": "Big shapes into a whole 320x240 bitmap (PSRAM on an ESP32, RAM2 on a Teensy)",
}
LIBS = ("lvgl", "gfx3", "gfx3+cache")


def mean(ratios):
    return math.exp(sum(map(math.log, ratios)) / len(ratios))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("logs", nargs="+")
    ap.add_argument("-o", "--output")
    args = ap.parse_args()
    data = {}  # target -> group -> case -> lib -> (ns, ram, stack)
    for path in args.logs:
        for lib, target, group, case, _, ns, ram, stack in read_rows(path):
            data.setdefault(target, {}).setdefault(group, {}).setdefault(case, {})[lib] = (ns, ram, stack)
    out = []
    for target, groups in data.items():
        count = "instructions" in target
        time = (lambda n: f"{n / 1000:.1f} k") if count else fmt_ns
        out += [f"## {target}", "", ("Instructions" if count else "Time") + " per call, lower is better. The ratios are LVGL over gfx3: **above 1 gfx3 is faster, below 1 LVGL is.**",
                "ram is the most heap a call takes, with any cache it keeps.", ""]
        out += ["| group | cases | gfx3 faster | geometric mean, no cache | with caches |", "|---|---:|---:|---:|---:|"]
        full = {g: {c: v for c, v in cases.items() if all(k in v for k in LIBS)} for g, cases in groups.items()}
        for g, cases in full.items():
            if not cases:
                continue
            a, b = ([v["lvgl"][0] / v[k][0] for v in cases.values()] for k in LIBS[1:])
            out.append(f"| {g} | {len(cases)} | {sum(r > 1 for r in b)} | {mean(a):.2f}x | {mean(b):.2f}x |")
        out.append("")
        for g, cases in full.items():
            if not cases:
                continue
            out += [f"### {g}: {GROUPS.get(g, '')}", "", "| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |",
                    "|---|" + "---:|" * 10]
            for c, v in cases.items():
                l, p, k = (v[x] for x in LIBS)
                out.append("| " + " | ".join([c, time(l[0]), time(p[0]), time(k[0]), f"{l[0] / p[0]:.2f}x", f"{l[0] / k[0]:.2f}x", fmt_ram(l[1]), fmt_ram(p[1]), fmt_ram(k[1]),
                                               fmt_ram(l[2]), fmt_ram(p[2])]) + " |")
            out.append("")
    text = "\n".join(out)
    if args.output:
        with open(args.output, "w", encoding="utf-8") as f:
            f.write(text)
        print(f"wrote {args.output}")
    else:
        print(text)


if __name__ == "__main__":
    main()
