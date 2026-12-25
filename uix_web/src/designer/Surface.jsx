// The screen that's being designed. uix draws it, and what's here is only what goes over the top:
// the handles, the lines that things snap to, and what the mouse does
import { useCallback, useEffect, useMemo, useRef, useState } from 'react';
import { Engine } from './engine';
import { formatOf } from './formats';
import { absolute, findNode, topmost, walk } from './model';
import { EVENT_TYPES, propOf, schemaOf } from './schema';
import { around, snap, snapLines } from './snap';
import { toKey } from './keys';
import { store } from './assets';
import Loading from '../components/Loading';

const HANDLES = [[-1, -1], [0, -1], [1, -1], [1, 0], [1, 1], [0, 1], [-1, 1], [-1, 0]];
const CURSORS = ["nwse-resize", "ns-resize", "nesw-resize", "ew-resize", "nwse-resize", "ns-resize", "nesw-resize", "ew-resize"];
const inside = (b, x, y) => x >= b.x && y >= b.y && x < b.x + b.w && y < b.y + b.h;

const Surface = ({ project, screenId, selection, select, change, insert, move, tool, setTool, zoom, using, scrolls, setScrolls, assetsVersion, onProblems, onEvent, onScreen, onOpen, onFiles, onAsset, commands }) => {
    const { display } = project;
    const canvas = useRef(null), frame = useRef(null), action = useRef(null);
    const [engine, setEngine] = useState(null);
    const [failed, setFailed] = useState(null);
    const [drag, setDrag] = useState(null);         // what's being moved: { boxes, guides, target, marquee }
    const [measured, setMeasured] = useState({});   // the sizes of labels that are as big as their text
    const { module } = formatOf(display);

    // ---- drawing ----
    const draw = useCallback((e) => {
        const { image, more } = e.draw();
        if (image && canvas.current) canvas.current.getContext("2d").putImageData(image, 0, 0);
        return more;
    }, []);
    const shape = useRef(display);
    shape.current = display;
    useEffect(() => {
        let gone = false;
        setFailed(null);
        Engine.create(shape.current).then((e) => { if (!gone) setEngine(e); }, (e) => { if (!gone) setFailed(e.message); });
        return () => { gone = true; setEngine(null); };
    }, [module, display.width, display.height]);
    useEffect(() => { if (engine) engine.palette(display); }, [engine, display]);

    // (while it's being used, it goes from screen to screen by itself)
    const first = using ? project.screens[0].id : screenId;
    const latest = useRef({});
    latest.current = { project, scrolls, onProblems, onEvent, onScreen };
    useEffect(() => {
        if (!engine) return;
        const errors = engine.assets(project.assets, store);
        const { problems, sizes } = engine.sync(project, using ? screenId : first, { live: using, scrolls: using ? {} : latest.current.scrolls });
        latest.current.onProblems({ controls: problems, assets: errors });
        setMeasured((was) => JSON.stringify(was) === JSON.stringify(sizes) ? was : sizes);
        draw(engine);
        // (screenId isn't a reason to start again while it's being used)
        // eslint-disable-next-line react-hooks/exhaustive-deps
    }, [engine, project, first, using, assetsVersion, draw]);

    // ---- using it ----
    const rooted = useRef(0);
    useEffect(() => {
        if (engine && using && rooted.current && rooted.current !== screenId) engine.root(screenId);
        rooted.current = using ? screenId : 0;
    }, [engine, using, screenId]);
    useEffect(() => {
        if (!engine || !using) return;
        let id, ticks = 0, last = 0;
        const graphs = [];
        walk(latest.current.project, (n) => { if (n.type === "graph") graphs.push(n); });
        const parents = new Map(), nodes = new Map();
        walk(latest.current.project, (n, parent) => { parents.set(n.id, parent); nodes.set(n.id, n); });
        const step = (now) => {
            id = requestAnimationFrame(step);
            if (now - last > 100) {
                last = now;
                for (const g of graphs) engine.samples(g.id, 61 + ticks, 1);
                ++ticks;
            }
            draw(engine);
            for (const e of engine.events()) {
                const type = EVENT_TYPES[e.type], from = nodes.get(e.id);
                // it goes to the control, and then to what it's in, until there's a handler
                let at = from, handler;
                for (; at; at = parents.get(at.id)) {
                    handler = at.events[type];
                    if (handler?.handler || handler?.screen) break;
                    handler = undefined;
                }
                if (from && !["enter", "leave"].includes(type)) latest.current.onEvent({ name: from.name, type, value: e.value, handler: handler?.handler });
                if (handler?.screen) {
                    engine.root(handler.screen);
                    rooted.current = handler.screen;
                    latest.current.onScreen(handler.screen);
                }
            }
        };
        id = requestAnimationFrame(step);
        return () => { cancelAnimationFrame(id); engine.pointer(0, 0, false, false); };
    }, [engine, using, draw]);
    const pointerNow = (e, down) => {
        const { x, y } = at(e);
        engine?.pointer(Math.max(0, Math.min(display.width - 1, x)), Math.max(0, Math.min(display.height - 1, y)), down, inside({ x: 0, y: 0, w: display.width, h: display.height }, x, y));
    };

    // ---- where things are ----
    const at = (e) => {
        const r = canvas.current.getBoundingClientRect();
        return { x: Math.floor((e.clientX - r.left) * display.width / r.width), y: Math.floor((e.clientY - r.top) * display.height / r.height) };
    };
    const box = useCallback((id) => {
        const b = absolute(project, id, scrolls), m = measured[id];
        return m ? { ...b, w: m.w, h: m.h } : b;
    }, [project, scrolls, measured]);
    const screen = project.screens.find((s) => s.id === screenId) ?? project.screens[0];
    // the frontmost control at a point. onlyContainers is for what something would be dropped in
    const hit = (x, y, { onlyContainers = false, except = [] } = {}) => {
        const go = (node, ox, oy) => {
            const s = scrolls[node.id] ?? { x: 0, y: 0 };
            for (const c of node.children.toReversed()) {
                const m = measured[c.id], b = { x: ox - s.x + c.bounds.x, y: oy - s.y + c.bounds.y, w: m?.w ?? c.bounds.w, h: m?.h ?? c.bounds.h };
                if (except.includes(c.id) || !inside(b, x, y)) continue;
                if (schemaOf(c).container) return go(c, b.x, b.y);
                if (!onlyContainers) return c;
            }
            return node;
        };
        return go(screen, 0, 0);
    };

    // ---- designing it ----
    const begin = (e, a) => {
        e.currentTarget.setPointerCapture?.(e.pointerId);
        action.current = { ...a, start: at(e), moved: false };
    };
    const down = (e) => {
        if (e.button !== 0) return;
        frame.current.focus({ preventScroll: true });
        if (using) { frame.current.setPointerCapture(e.pointerId); return pointerNow(e, true); }
        const p = at(e);
        if (tool) return begin(e, { kind: "draw", type: tool, parent: hit(p.x, p.y, { onlyContainers: true }).id });
        const node = hit(p.x, p.y), add = e.ctrlKey || e.metaKey || e.shiftKey;
        if (node.id === screen.id) {
            if (!add) select([screen.id]);
            return begin(e, { kind: "marquee", add });
        }
        const already = selection.includes(node.id);
        const ids = add ? (already ? selection.filter((i) => i !== node.id) : [node.id, ...selection.filter((i) => i !== screen.id)]) : already ? [node.id, ...selection.filter((i) => i !== node.id)] : [node.id];
        select(ids);
        if (ids.length) beginMove(e, ids, add ? undefined : node.id);
    };
    const beginMove = (e, ids, only) => {
        const moving = topmost(project, ids).filter((i) => i !== screen.id);
        const parent = findNode(project, ids[0])?.parent;
        if (!parent || !moving.length) return;
        const others = parent.children.filter((c) => !moving.includes(c.id)).map((c) => box(c.id));
        begin(e, { kind: "move", moving, only, boxes: Object.fromEntries(moving.map((i) => [i, box(i)])), lines: snapLines(others, box(parent.id)) });
    };
    const beginResize = (e, side) => {
        e.stopPropagation();
        if (e.button !== 0) return;
        const parent = findNode(project, selection[0]).parent, ids = selection.filter((i) => i !== screen.id);
        const others = parent.children.filter((c) => !ids.includes(c.id)).map((c) => box(c.id));
        begin(e, { kind: "size", side, ids, boxes: Object.fromEntries(ids.map((i) => [i, box(i)])), lines: snapLines(others, box(parent.id)) });
    };
    // shows where things would be, without changing the project
    const show = (boxes, a) => {
        for (const [key, b] of Object.entries(boxes)) {
            const id = Number(key), was = a.boxes[id], n = findNode(project, id).node.bounds;
            engine?.bounds(id, { x: n.x + b.x - was.x, y: n.y + b.y - was.y, w: b.w, h: b.h });
        }
        if (engine) draw(engine);
    };
    const pointerMove = (e) => {
        if (using) return pointerNow(e, e.buttons === 1);
        const a = action.current;
        if (!a) return;
        const p = at(e);
        const dx = p.x - a.start.x, dy = p.y - a.start.y;
        if (!a.moved && Math.hypot(dx, dy) * zoom < 4) return;
        a.moved = true;
        const free = e.altKey, reach = Math.max(1, Math.round(8 / zoom));
        if (a.kind === "marquee" || a.kind === "draw") {
            a.area = { x: Math.min(a.start.x, p.x), y: Math.min(a.start.y, p.y), w: Math.abs(dx), h: Math.abs(dy) };
            return setDrag({ marquee: a.area });
        }
        if (a.kind === "move") {
            const all = around(Object.values(a.boxes)), to = { ...all, x: all.x + dx, y: all.y + dy };
            const s = free ? { dx: 0, dy: 0, guides: [] } : snap(a.lines, to, { reach });
            const boxes = Object.fromEntries(a.moving.map((i) => [i, { ...a.boxes[i], x: a.boxes[i].x + dx + s.dx, y: a.boxes[i].y + dy + s.dy }]));
            const target = hit(p.x, p.y, { onlyContainers: true, except: a.moving });
            Object.assign(a, { dx: dx + s.dx, dy: dy + s.dy, target: target.id });
            show(boxes, a);
            const from = findNode(project, a.moving[0]).parent.id;
            return setDrag({ boxes, guides: s.guides, target: target.id !== from ? target.id : undefined });
        }
        const [sx, sy] = a.side, b0 = a.boxes[a.ids[0]];
        const sized = (b, mx, my) => {
            const w = Math.max(1, b.w + sx * mx), h = Math.max(1, b.h + sy * my);
            return { x: sx < 0 ? b.x + b.w - w : b.x, y: sy < 0 ? b.y + b.h - h : b.y, w, h };
        };
        const s = free ? { dx: 0, dy: 0, guides: [] } : snap(a.lines, sized(b0, dx, dy), { reach, sidesX: sx === 0 ? [] : [sx < 0 ? 0 : 2], sidesY: sy === 0 ? [] : [sy < 0 ? 0 : 2] });
        const boxes = Object.fromEntries(a.ids.map((i) => [i, sized(a.boxes[i], dx + s.dx, dy + s.dy)]));
        a.to = boxes;
        show(boxes, a);
        setDrag({ boxes, guides: s.guides });
    };
    const up = (e) => {
        if (using) return pointerNow(e, false);
        const a = action.current;
        action.current = null;
        setDrag(null);
        if (!a) return;
        if (a.kind === "draw") {
            const s = a.area && a.area.w > 3 && a.area.h > 3 ? a.area : a.start;
            insert(a.type, a.parent, s);
            setTool(null);
        } else if (a.kind === "marquee" && a.area) {
            const ids = screen.children.filter((c) => { const b = box(c.id), m = a.area; return b.x < m.x + m.w && b.y < m.y + m.h && b.x + b.w > m.x && b.y + b.h > m.y; }).map((c) => c.id);
            select(a.add ? [...new Set([...selection.filter((i) => i !== screen.id), ...ids])] : ids.length ? ids : [screen.id]);
        } else if (a.kind === "move" && !a.moved && a.only) select([a.only]);
        else if (a.kind === "move" && a.moved) move(a.moving, a.dx, a.dy, a.target);
        else if (a.kind === "size" && a.to) {
            const { to, boxes } = a;
            change((p) => Object.keys(to).reduce((q, key) => {
                const id = Number(key), d = { x: to[id].x - boxes[id].x, y: to[id].y - boxes[id].y };
                return commands.setBounds(q, id, (b) => ({ x: b.x + d.x, y: b.y + d.y, w: to[id].w, h: to[id].h }));
            }, p));
        }
    };
    const cancel = () => {
        if (!action.current) return false;
        action.current = null;
        setDrag(null);
        if (engine) { engine.sync(project, screenId, { scrolls }); draw(engine); }
        return true;
    };
    const wheel = (e) => {
        // a scroll panel can be scrolled while it's being designed, to get at the rest of it
        if (using || !e.deltaY && !e.deltaX) return;
        const p = at(e);
        let node = hit(p.x, p.y);
        while (node && node.type !== "scroll_panel") node = findNode(project, node.id).parent;
        if (!node) return;
        const most = around([{ x: 0, y: 0, w: node.bounds.w, h: node.bounds.h }, ...node.children.map((c) => c.bounds)]), margin = propOf(node, "margin");
        const was = scrolls[node.id] ?? { x: 0, y: 0 }, across = e.shiftKey ? e.deltaY : e.deltaX, along = e.shiftKey ? 0 : e.deltaY;
        const to = {
            x: Math.round(Math.max(0, Math.min(was.x + across / zoom, most.x + most.w + margin - node.bounds.w))),
            y: Math.round(Math.max(0, Math.min(was.y + along / zoom, most.y + most.h + margin - node.bounds.h)))
        };
        if (to.x === was.x && to.y === was.y) return;
        setScrolls({ ...scrolls, [node.id]: to });
        engine?.scroll(node.id, to.x, to.y);
        if (engine) draw(engine);
    };
    const key = (e, isDown) => {
        if (using) {
            const k = toKey(e);
            // (the tab key goes to the next control, and shift and escape is the way out for the keyboard)
            if (isDown && e.key === "Escape" && e.shiftKey) return frame.current.blur();
            if (!k || (e.ctrlKey && k.code === 1)) return;
            e.preventDefault();
            if (!e.repeat) engine?.key(k.code, k.character, k.modifiers, isDown);
        } else if (isDown) {
            if (e.key === "Escape" && (cancel() || tool)) { setTool(null); e.preventDefault(); return; }
            commands.key(e);
        }
    };
    const drop = (e) => {
        e.preventDefault();
        const p = at(e), type = e.dataTransfer.getData("application/x-uix-control"), asset = e.dataTransfer.getData("application/x-uix-asset");
        if (type) insert(type, hit(p.x, p.y, { onlyContainers: true }).id, p);
        else if (asset) onAsset(Number(asset), hit(p.x, p.y), p);
        else if (e.dataTransfer.files.length) onFiles([...e.dataTransfer.files], { node: hit(p.x, p.y), at: p });
    };

    const chosen = useMemo(() => using ? [] : selection.filter((id) => id !== screenId && findNode(project, id)?.screen.id === screenId), [using, selection, project, screenId]);
    const boxOf = (id) => drag?.boxes?.[id] ?? box(id);
    const style = (b) => ({ left: b.x * zoom, top: b.y * zoom, width: b.w * zoom, height: b.h * zoom });
    const hidden = using ? [] : (() => { const ids = []; walk({ screens: [screen] }, (n) => !n.visible && n.id !== screen.id && ids.push(n.id)); return ids; })();
    return (
        <div className="surfaceRoom">
            {failed && <p className="error">{failed}</p>}
            {!engine && !failed && <div className="surfaceLoading"><Loading>Getting the display ready</Loading></div>}
            <div ref={frame} className={`surface${tool ? " drawing" : ""}${using ? " using" : ""}`} tabIndex={0} role="application"
                aria-label={using ? "The screen, being used" : "The design surface"} style={{ width: display.width * zoom, height: display.height * zoom }}
                onPointerDown={down} onPointerMove={pointerMove} onPointerUp={up} onPointerCancel={() => using ? engine?.pointer(0, 0, false, false) : cancel()}
                onPointerLeave={(e) => using && e.buttons === 0 && engine?.pointer(0, 0, false, false)}
                onKeyDown={(e) => key(e, true)} onKeyUp={(e) => using && key(e, false)} onWheel={wheel}
                onDoubleClick={(e) => { if (!using) { const p = at(e), n = hit(p.x, p.y); if (n.id !== screen.id) onOpen(n); } }}
                onDragOver={(e) => { e.preventDefault(); e.dataTransfer.dropEffect = "copy"; }} onDrop={drop}>
                <canvas ref={canvas} width={display.width} height={display.height} />
                {hidden.map((id) => <div key={id} className="hiddenControl" style={style(boxOf(id))} />)}
                {drag?.target !== undefined && <div className="dropInto" style={style(box(drag.target))} />}
                {chosen.map((id, i) => <div key={id} className={i === 0 ? "chosen main" : "chosen"} style={style(boxOf(id))}>
                    {i === 0 && HANDLES.map((h, j) => <span key={j} className="grip" style={{ left: `${(h[0] + 1) * 50}%`, top: `${(h[1] + 1) * 50}%`, cursor: CURSORS[j] }} onPointerDown={(e) => beginResize(e, h)} />)}
                </div>)}
                {drag?.guides?.map((g, i) => <div key={i} className="guide" style={{ left: g.x1 * zoom, top: g.y1 * zoom, width: Math.max(1, (g.x2 - g.x1) * zoom), height: Math.max(1, (g.y2 - g.y1) * zoom) }} />)}
                {drag?.marquee && <div className="marquee" style={style(drag.marquee)} />}
                {drag?.boxes && chosen[0] !== undefined && drag.boxes[chosen[0]] && (() => { const b = drag.boxes[chosen[0]]; return <output className="sizeTip" style={{ left: b.x * zoom, top: (b.y + b.h) * zoom + 8 }}>{b.x}, {b.y} · {b.w} × {b.h}</output>; })()}
            </div>
        </div>
    );
};
export default Surface;
