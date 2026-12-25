// The wasm module (wasm/src/designer.cpp), and what it needs to be told about a project
import { formatOf, fullPalette } from './formats';
import { isGradient, propOf, schemaOf, STATES, FITS } from './schema';
import { toNumber } from './colors';

const loaders = import.meta.glob('./wasm/uix_*.js');
const loaded = new Map();
const load = (name) => {
    if (!loaded.has(name)) {
        const loader = loaders[`./wasm/uix_${name}.js`];
        if (!loader) return Promise.reject(new Error(`There's no wasm module for ${name}. Run build-web.ps1`));
        loaded.set(name, loader().then((m) => m.default()));
    }
    return loaded.get(name);
};

export class Engine {
    static async create(display) {
        const e = new Engine();
        e.m = await load(formatOf(display).module);
        e.scratch = e.m._malloc(1 << 16);
        e.scratchSize = 1 << 16;
        e.sent = new Set();  // the assets that it has
        e.width = display.width;
        e.height = display.height;
        e.pixels = e.m._uix_start(display.width, display.height);
        e.palette(display);
        return e;
    }
    palette(display) {
        fullPalette(display).forEach((c, i) => this.m._uix_palette(i, toNumber(c)));
    }
    // copies strings or bytes in, and gives back where they are. They last until the next call
    put(...items) {
        const bytes = items.map((s) => typeof s === "string" ? new TextEncoder().encode(s.replaceAll("\0", "") + "\0") : s);
        const total = bytes.reduce((n, b) => n + ((b.length + 7) & ~7), 0);
        if (total > this.scratchSize) {
            this.m._free(this.scratch);
            this.scratch = this.m._malloc(total);
            this.scratchSize = total;
        }
        let at = this.scratch;
        return bytes.map((b) => {
            const p = at;
            this.m.HEAPU8.set(b, p);
            at += (b.length + 7) & ~7;
            return p;
        });
    }
    // The picture, if it's changed since the last time. more says to call it again soon
    draw() {
        const result = this.m._uix_update();
        const image = result & 1 ? new ImageData(new Uint8ClampedArray(this.m.HEAPU8.buffer, this.pixels, this.width * this.height * 4).slice(), this.width, this.height) : undefined;
        return { image, more: (result & 2) !== 0 };
    }
    // store has the files' bytes. Returns what it couldn't read, by id
    assets(list, store) {
        const errors = {};
        for (const a of list) {
            if (a.kind === "icon") {
                const b = store.bitmap(a);
                const key = `${a.id}:${a.height}:${a.bits}`;
                if (!b || this.sent.has(key)) continue;
                const [data] = this.put(b.data);
                this.m._uix_icon(a.id, b.width, b.height, a.bits, data, b.data.length);
                for (const k of this.sent) if (typeof k === "string" && k.startsWith(`${a.id}:`)) this.sent.delete(k);
                this.sent.add(key);
            } else if (!this.sent.has(a.id)) {
                const bytes = store.bytes(a.id);
                if (!bytes) continue;
                const [kind, data] = this.put(a.format, bytes);
                const r = (a.kind === "font" ? this.m._uix_font : this.m._uix_image)(a.id, kind, data, bytes.length);
                if (r === 0) this.sent.add(a.id);
                else errors[a.id] = r;
            }
        }
        return errors;
    }
    paint(call, id, name, value) {
        const stops = value === null ? [] : isGradient(value) ? value.stops : [{ at: 0, color: value }];
        const colors = new Uint8Array(new Uint32Array(stops.map((s) => toNumber(s.color))).buffer);
        const offsets = new Uint8Array(new Int32Array(stops.map((s) => Math.round(s.at * 10))).buffer);
        const [n, c, o] = this.put(name, colors, offsets);
        call(...id, n, stops.length, isGradient(value) ? FITS.indexOf(value.fit) : 0, c, o);
    }
    themes(list) {
        for (const t of list) {
            this.m._uix_theme(t.id, t.base === "light" ? 1 : 0);
            STATES.forEach((state, i) => {
                for (const [name, v] of Object.entries(t.states[state] ?? {})) {
                    if (["background", "border", "foreground", "accent", "handle.background", "handle.border"].includes(name)) {
                        this.paint(this.m._uix_style_paint, [t.id, i], name, v);
                    } else {
                        const [n] = this.put(name);
                        const [a, b] = Array.isArray(v) ? v : [name === "shadow_color" ? toNumber(v) : Number(v), 0];
                        this.m._uix_style(t.id, i, n, a, b);
                    }
                }
            });
        }
    }
    set(node, p) {
        const v = propOf(node, p.n), id = node.id;
        const number = (a, b = 0, c = 0, d = 0) => this.m._uix_number(id, this.put(p.n)[0], a, b, c, d);
        switch (p.k) {
            case "int": case "enum": return number(v);
            case "bool": return p.cache ? 1 : number(v ? 1 : 0);
            case "ints": return number(...v);
            case "bools": return number(...v.map(Number));
            case "text": case "lines": return this.m._uix_text(id, ...this.put(p.n, v));
            case "font": case "icon": case "image": return v ? this.m._uix_asset(id, this.put(p.n)[0], v) : 1;
            case "color": if (v === null) return 1; // falls through
            case "paint": return v === null ? 1 : this.paint(this.m._uix_paint_value, [id], p.n, v);
            case "graph_lines": {
                const colors = new Uint8Array(new Uint32Array(v.map((l) => toNumber(l.color))).buffer);
                const sizes = new Uint8Array(new Int32Array(v.map((l) => l.samples)).buffer);
                const [n, c, s] = this.put(p.n, colors, sizes);
                this.m._uix_paint_value(id, n, v.length, 0, c, s);
                return this.m._uix_samples(id, 0, Math.max(0, ...v.map((l) => l.samples)));
            }
        }
        return 0;
    }
    bounds(id, b) { this.m._uix_bounds(id, b.x, b.y, b.w, b.h); }
    boundsOf(id) {
        const at = this.m._uix_get_bounds(id) >> 2;
        const [x, y, w, h] = this.m.HEAP32.subarray(at, at + 4);
        return { x, y, w, h };
    }
    // Makes it all again. Returns { problems, sizes }: what a control couldn't take, and
    // the sizes of labels that are as big as their text, by id
    sync(project, screenId, { live = false, scrolls = {} } = {}) {
        this.m._uix_clear();
        this.themes(project.themes);
        const problems = {}, sizes = {};
        const add = (node, parent) => {
            const isScreen = parent === 0;
            this.m._uix_add(node.id, this.put(node.type)[0], parent);
            if (!isScreen) this.bounds(node.id, node.bounds);
            this.m._uix_use_theme(node.id, node.theme);
            for (const p of schemaOf(node).props) {
                if (node.type === "scroll_panel" && isScreen && p.n === "framed") continue;
                if (this.set(node, p) === -1) problems[node.id] = p.k === "text" ? `${schemaOf(node).label} can't hold that text` : `The ${p.k} couldn't be read`;
            }
            this.m._uix_finish(node.id);
            const [visible, enabled] = this.put("visible", "enabled");
            // (what's hidden still has to be found while it's being designed, so it's the page that shows that it is)
            if (!node.visible && live) this.m._uix_number(node.id, visible, 0, 0, 0, 0);
            if (!node.enabled) this.m._uix_number(node.id, enabled, 0, 0, 0, 0);
            if (node.type === "label" && propOf(node, "autosize")) sizes[node.id] = this.boundsOf(node.id);
            for (const c of node.children) add(c, node.id);
        };
        // while it's being used, every screen has to be there, so that it can go from one to another
        for (const s of project.screens) if (live || s.id === screenId) add(s, 0);
        this.m._uix_root(screenId);
        for (const [id, at] of Object.entries(scrolls)) this.m._uix_scroll(Number(id), at.x, at.y);
        return { problems, sizes };
    }
    root(id) { this.m._uix_root(id); }
    scroll(id, x, y) { this.m._uix_scroll(id, x, y); }
    pointer(x, y, down, over) { this.m._uix_pointer(x, y, down ? 1 : 0, over ? 1 : 0); }
    key(code, character, modifiers, down) { this.m._uix_key(code, character, modifiers, down ? 1 : 0); }
    samples(id, from, count) { this.m._uix_samples(id, from, count); }
    events() {
        const n = this.m._uix_event_count();
        if (n === 0) return [];
        const at = this.m._uix_events() >> 2;
        const all = Array.from({ length: n }, (_, i) => ({ id: this.m.HEAP32[at + i * 3], type: this.m.HEAP32[at + i * 3 + 1], value: this.m.HEAP32[at + i * 3 + 2] }));
        this.m._uix_events_clear();
        return all;
    }
}
