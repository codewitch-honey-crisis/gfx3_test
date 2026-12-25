// Lines that things being moved stick to: the edges and middles of what's beside them, what they're
// in, and a gap of 8 pixels from either. All in the screen's coordinates
const GAP = 8;
const edges = (a, n) => [a, a + n / 2, a + n];
export const snapLines = (others, parent) => {
    const x = [], y = [];
    const add = (to, at, from, until) => to.push({ at, from, until });
    for (const o of others) {
        for (const at of edges(o.x, o.w)) add(x, at, o.y, o.y + o.h);
        for (const at of edges(o.y, o.h)) add(y, at, o.x, o.x + o.w);
        x.push({ at: o.x - GAP, from: o.y, until: o.y + o.h, side: 2 }, { at: o.x + o.w + GAP, from: o.y, until: o.y + o.h, side: 0 });
        y.push({ at: o.y - GAP, from: o.x, until: o.x + o.w, side: 2 }, { at: o.y + o.h + GAP, from: o.x, until: o.x + o.w, side: 0 });
    }
    for (const at of edges(parent.x, parent.w)) add(x, at, parent.y, parent.y + parent.h);
    for (const at of edges(parent.y, parent.h)) add(y, at, parent.x, parent.x + parent.w);
    x.push({ at: parent.x + GAP, from: parent.y, until: parent.y + parent.h, side: 0 }, { at: parent.x + parent.w - GAP, from: parent.y, until: parent.y + parent.h, side: 2 });
    y.push({ at: parent.y + GAP, from: parent.x, until: parent.x + parent.w, side: 0 }, { at: parent.y + parent.h - GAP, from: parent.x, until: parent.x + parent.w, side: 2 });
    return { x, y };
};
// How far to nudge a box, so that one of its sides is on a line. sides: which of its left (0), middle (1) and right (2) can
const nearest = (lines, start, size, sides, reach) => {
    let best;
    for (const side of sides) {
        const at = start + size * side / 2;
        for (const l of lines) {
            if (l.side !== undefined && l.side !== side) continue;
            const by = l.at - at;
            // (a middle can be on half a pixel, which nothing can be moved to)
            if (Math.abs(by) <= reach && Number.isInteger(by) && (!best || Math.abs(by) < Math.abs(best.by))) best = { by, line: l };
        }
    }
    return best;
};
export const snap = (lines, box, { sidesX = [0, 2, 1], sidesY = [0, 2, 1], reach = 5 } = {}) => {
    const x = nearest(lines.x, box.x, box.w, sidesX, reach), y = nearest(lines.y, box.y, box.h, sidesY, reach);
    const dx = x?.by ?? 0, dy = y?.by ?? 0, guides = [];
    if (x) guides.push({ x1: x.line.at, x2: x.line.at, y1: Math.min(x.line.from, box.y + dy), y2: Math.max(x.line.until, box.y + dy + box.h) });
    if (y) guides.push({ y1: y.line.at, y2: y.line.at, x1: Math.min(y.line.from, box.x + dx), x2: Math.max(y.line.until, box.x + dx + box.w) });
    return { dx, dy, guides };
};
export const around = (boxes) => {
    const x = Math.min(...boxes.map((b) => b.x)), y = Math.min(...boxes.map((b) => b.y));
    return { x, y, w: Math.max(...boxes.map((b) => b.x + b.w)) - x, h: Math.max(...boxes.map((b) => b.y + b.h)) - y };
};
