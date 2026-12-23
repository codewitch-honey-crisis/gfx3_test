#!/usr/bin/env python3
"""Collates bench results into one markdown table per target.

Inputs are any mix of the CSV files the desktop runners write
(out/bench_gfx2.csv, out/bench_gfx3.csv) and saved serial monitor logs from
the ESP32 runs: only lines starting with "bench," are read.

Rows join on (group, case, variant). There is one column per library. When
the same library and target appear in more than one input (a run before and
after a change, say), each input gets its own column, named lib:file. With
exactly two columns a ratio column is added: first / second, so above 1 means
the second column is faster. Files that have no case in common are parts of
one run, and share a column.

Runs that counted memory have a ram column per library too: the most heap one
call takes, its caches included. 0 is a draw that needs no heap; an empty cell
wasn't counted (older files). Runs that measured the stack have a column for
that too.

usage: collate.py [-o out.md] [--order a,b] INPUT...
  --order  column order by name or prefix, e.g. --order gfx2,gfx3 (default:
           the order the inputs are given)
"""
import argparse
import csv
import os
import sys

GROUP_ORDER = ["sram", "draw", "text", "image", "dither", "fmt", "pixel", "gfx3", "shadow", "aa"]


def read_rows(path):
    with open(path, encoding="utf-8", errors="replace") as f:
        for line in f:
            line = line.strip()
            # monitor logs can carry a timestamp or prefix before the row
            at = line.find("bench,")
            if at < 0:
                continue
            fields = next(csv.reader([line[at:]]))
            if len(fields) not in (8, 9, 10) or fields[1] == "lib":  # 8: before there was a ram field, 9: or a stack one
                continue
            _, lib, target, group, case, variant, ns, calls = fields[:8]
            ram = fields[8] if len(fields) > 8 else ""
            stack = fields[9] if len(fields) > 9 else ""
            try:
                yield lib, target, group, case, variant, float(ns), int(ram) if ram else None, int(stack) if stack else None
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


def fmt_ram(n):
    if n is None:
        return ""
    return f"{n / 1024:.1f} KB" if n >= 10240 else f"{n} B"


def aa_table(cols_data, cols):
    """The aa group again, one row per shape: gfx3 against each 2.x rasterizer.

    The main table joins on the variant, so 2.x's canvas (and its star, which
    only the canvas can fill) never shares a row with gfx3. gfx3's one
    rasterizer replaces all of 2.x's: its aa_ routines and its canvas here,
    and its vector font rasterizer once gfx3 draws text. Ratios are 2.x time
    over gfx3 time, so above 1 means gfx3 is faster: aa_ against gfx3 with no
    cache, aa_+cache against gfx3+cache, and the canvas against gfx3+cache
    (the canvas keeps its own heap buffers).
    """
    c2 = next((c for c in cols if c == "gfx2" or c.startswith("gfx2:")), None)
    c3 = next((c for c in cols if c == "gfx3" or c.startswith("gfx3:")), None)
    if len(cols) != 2 or not c2 or not c3:
        return []
    d2, d3 = cols_data[c2], cols_data[c3]
    cases = []
    for d in (d2, d3):
        for g, case, _v in d:
            if g == "aa" and case not in cases:
                cases.append(case)
    if not cases:
        return []

    def r(a, b):
        return f"{a / b:.2f}x" if a and b else ""

    out = ["### aa: gfx3 against each 2.x rasterizer\n",
           "One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. "
           "Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).\n",
           "| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |",
           "|---|---:|---:|---:|---:|---:|---:|---:|---:|"]
    for case in cases:
        a = d2.get(("aa", case, "aa"))
        ac = d2.get(("aa", case, "aa+cache"))
        cv = d2.get(("aa", case, "canvas"))
        g = d3.get(("aa", case, "aa"))
        gc = d3.get(("aa", case, "aa+cache"))
        out.append("| " + " | ".join([case, fmt_ns(a), fmt_ns(ac), fmt_ns(cv), fmt_ns(g), fmt_ns(gc),
                                         r(a, g), r(ac, gc), r(cv, gc)]) + " |")
    out.append("")
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("inputs", nargs="+")
    ap.add_argument("-o", "--output")
    ap.add_argument("--order")
    args = ap.parse_args()

    # (target) -> column -> (group, case, variant) -> ns
    data = {}
    # (target, column) -> (group, case, variant) -> bytes
    rams = {}
    stacks = {}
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
    # the same library on the same target in several files is one run in parts
    # when no case is in two of them (a Teensy's images are a build of their own)
    cases = {}
    for path, rows in rows_by_file:
        for lib, target, group, case, variant, *_ in rows:
            cases.setdefault((target, lib), {}).setdefault(path, set()).add((group, case, variant))
    in_parts = {k for k, by_file in cases.items() if sum(map(len, by_file.values())) == len(set().union(*by_file.values()))}
    col_order = {}
    for path, rows in rows_by_file:
        stem = os.path.splitext(os.path.basename(path))[0]
        for lib, target, group, case, variant, ns, ram, stack in rows:
            col = lib if (target, lib) in in_parts else f"{lib}:{stem}"
            cols = data.setdefault(target, {})
            col_order.setdefault(target, [])
            if col not in col_order[target]:
                col_order[target].append(col)
            cols.setdefault(col, {})[(group, case, variant)] = ns
            if ram is not None:
                rams.setdefault((target, col), {})[(group, case, variant)] = ram
            if stack is not None:
                stacks.setdefault((target, col), {})[(group, case, variant)] = stack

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
        ram_cols = [c for c in cols if (target, c) in rams]
        head += [f"{c} ram" for c in ram_cols]
        stack_cols = [c for c in cols if (target, c) in stacks]
        head += [f"{c} stack" for c in stack_cols]
        out.append(f"## {target}\n")
        if ratio:
            out.append(f"Time per call, lower is better. The last column is {cols[0]} time over {cols[1]} time: above 1 means {cols[1]} is faster.\n")
        else:
            out.append("Time per call, lower is better.\n")
        if ram_cols:
            out.append("ram is the most heap one call takes, its caches included (0 B: none).\n")
        if stack_cols:
            out.append("stack is the most stack one call takes, measured by running it.\n")
        out.append("| " + " | ".join(head) + " |")
        out.append("|" + "|".join(["---"] * 3 + ["---:"] * (len(head) - 3)) + "|")
        for k in keys:
            vals = [data[target][c].get(k) for c in cols]
            cells = list(k) + [fmt_ns(v) for v in vals]
            if ratio:
                a, b = vals
                cells.append(f"{a / b:.2f}x" if a and b else "")
            cells += [fmt_ram(rams[(target, c)].get(k)) for c in ram_cols]
            cells += [fmt_ram(stacks[(target, c)].get(k)) for c in stack_cols]
            out.append("| " + " | ".join(cells) + " |")
        out.append("")
        out.extend(aa_table(data[target], cols))
    text = "\n".join(out)
    if args.output:
        with open(args.output, "w", encoding="utf-8") as f:
            f.write(text)
        print(f"wrote {args.output}")
    else:
        print(text)


if __name__ == "__main__":
    main()
