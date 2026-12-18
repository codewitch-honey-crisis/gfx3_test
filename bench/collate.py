#!/usr/bin/env python3
"""Collates bench results into one markdown table per target.

Inputs are any mix of the CSV files the desktop runners write
(out/bench_gfx2.csv, out/bench_gfx3.csv) and saved serial monitor logs from
the ESP32 runs: only lines starting with "bench," are read.

Rows join on (group, case, variant). There is one column per library. When
the same library and target appear in more than one input (a run before and
after a change, say), each input gets its own column, named lib:file. With
exactly two columns a ratio column is added: first / second, so above 1 means
the second column is faster.

usage: collate.py [-o out.md] [--order a,b] INPUT...
  --order  column order by name or prefix, e.g. --order gfx2,gfx3 (default:
           the order the inputs are given)
"""
import argparse
import csv
import os
import sys

GROUP_ORDER = ["sram", "draw", "fmt", "pixel", "gfx3", "aa"]


def read_rows(path):
    with open(path, encoding="utf-8", errors="replace") as f:
        for line in f:
            line = line.strip()
            # monitor logs can carry a timestamp or prefix before the row
            at = line.find("bench,")
            if at < 0:
                continue
            fields = next(csv.reader([line[at:]]))
            if len(fields) != 8 or fields[1] == "lib":
                continue
            _, lib, target, group, case, variant, ns, calls = fields
            try:
                yield lib, target, group, case, variant, float(ns), int(calls)
            except ValueError:
                continue


def fmt_ns(ns):
    if ns is None:
        return ""
    if ns >= 1e6:
        return f"{ns / 1e6:.2f} ms"
    if ns >= 1e4:
        return f"{ns / 1e3:.1f} us"
    return f"{ns:.0f} ns"


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("inputs", nargs="+")
    ap.add_argument("-o", "--output")
    ap.add_argument("--order")
    args = ap.parse_args()

    # (target) -> column -> (group, case, variant) -> ns
    data = {}
    # (target, lib) -> files that hold it, to name columns
    files_for = {}
    rows_by_file = []
    for path in args.inputs:
        rows = list(read_rows(path))
        if not rows:
            print(f"note: no bench rows in {path}", file=sys.stderr)
        rows_by_file.append((path, rows))
        for lib, target, *_ in rows:
            files_for.setdefault((target, lib), [])
            if path not in files_for[(target, lib)]:
                files_for[(target, lib)].append(path)
    col_order = {}
    for path, rows in rows_by_file:
        stem = os.path.splitext(os.path.basename(path))[0]
        for lib, target, group, case, variant, ns, _calls in rows:
            col = lib if len(files_for[(target, lib)]) == 1 else f"{lib}:{stem}"
            cols = data.setdefault(target, {})
            col_order.setdefault(target, [])
            if col not in col_order[target]:
                col_order[target].append(col)
            cols.setdefault(col, {})[(group, case, variant)] = ns

    out = []
    for target in data:
        cols = col_order[target]
        if args.order:
            want = [w.strip() for w in args.order.split(",") if w.strip()]

            def rank(c):
                for i, w in enumerate(want):
                    if c == w or c.startswith(w + ":") or c.startswith(w):
                        return i
                return len(want)

            cols = sorted(cols, key=lambda c: (rank(c), cols.index(c)))
        keys = []
        for c in cols:
            for k in data[target][c]:
                if k not in keys:
                    keys.append(k)
        keys.sort(key=lambda k: GROUP_ORDER.index(k[0]) if k[0] in GROUP_ORDER else len(GROUP_ORDER))
        ratio = len(cols) == 2
        head = ["group", "case", "variant"] + cols + ([f"{cols[0]} / {cols[1]}"] if ratio else [])
        out.append(f"## {target}\n")
        if ratio:
            out.append(f"Time per call, lower is better. The last column is {cols[0]} time over {cols[1]} time: above 1 means {cols[1]} is faster.\n")
        else:
            out.append("Time per call, lower is better.\n")
        out.append("| " + " | ".join(head) + " |")
        out.append("|" + "|".join(["---"] * 3 + ["---:"] * (len(head) - 3)) + "|")
        for k in keys:
            vals = [data[target][c].get(k) for c in cols]
            cells = list(k) + [fmt_ns(v) for v in vals]
            if ratio:
                a, b = vals
                cells.append(f"{a / b:.2f}x" if a and b else "")
            out.append("| " + " | ".join(cells) + " |")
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
