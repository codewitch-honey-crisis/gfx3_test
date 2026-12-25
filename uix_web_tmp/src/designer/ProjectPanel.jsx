// The display, and what the code is for
import { ColorField, Field, NumberField } from './Fields';
import { formatOf, FORMATS, fullPalette, PALETTES } from './formats';
import { COMING, targetOf, TARGETS } from './generator';
import { BOARDS, boardOf } from './generator/boards';

const SIZES = [[128, 64], [135, 240], [240, 135], [240, 240], [240, 320], [320, 240], [480, 320], [480, 480], [720, 720], [800, 480], [1024, 600], [200, 200], [296, 128], [400, 300]];
const ProjectPanel = ({ project, change }) => {
    const { display, target } = project, format = formatOf(display), board = boardOf(target.options);
    const setDisplay = (d, key) => change((p) => ({ ...p, display: { ...p.display, ...d } }), key && `display:${key}`);
    const setOptions = (o) => change((p) => ({ ...p, target: { ...p.target, options: { ...p.target.options, ...o } } }));
    const setCustom = (c, key) => setDisplay({ custom: { ...display.custom, ...c } }, key);
    // (a board's display is what it is)
    const setBoard = (id, target = project.target) => change((p) => {
        const b = BOARDS.find((x) => x.id === id), next = { ...p, target: { ...target, options: { ...target.options, board: id } } };
        return b.custom ? next : { ...next, display: { ...p.display, width: b.width, height: b.height, format: "rgb16", endian: b.endian ?? "big", custom: { ...p.display.custom, on: false } } };
    });
    const colors = format.colors && format.colors <= 16 ? fullPalette(display).slice(0, Math.max(2, Math.min(display.palette.length || 2, format.colors))) : [];
    const swapped = { width: display.height, height: display.width };
    const text = (label, key, placeholder, hint) => <div className="field wide"><label htmlFor={`c${key}`}>{label}</label><div><input id={`c${key}`} type="text" spellCheck="false" value={display.custom[key]} placeholder={placeholder} onChange={(e) => setCustom({ [key]: e.target.value }, key)} />{hint && <span className="hint">{hint}</span>}</div></div>;
    return <div className="properties">
        <h2>Project</h2>
        <section><h3>Platform</h3>
            <div className="field"><label htmlFor="target">Code for</label><div><select id="target" value={targetOf(project).id} onChange={(e) => {
                const to = { ...target, id: e.target.value };
                if (to.id === "espidf" && target.id !== "espidf") setBoard(board.id, to);
                else change((p) => ({ ...p, target: to }));
            }}>{TARGETS.map((t) => <option key={t.id} value={t.id}>{t.label}</option>)}{COMING.map((c) => <option key={c} disabled>{c} (not yet)</option>)}</select></div></div>
            {target.id === "espidf" && <>
                <div className="field"><label htmlFor="board">Board</label><div><select id="board" value={board.id} onChange={(e) => setBoard(e.target.value)}>{BOARDS.map((b) => <option key={b.id} value={b.id}>{b.label}</option>)}</select></div></div>
                <div className="field"><label htmlFor="build">Built with</label><div><select id="build" value={target.options.build ?? "pio"} onChange={(e) => setOptions({ build: e.target.value })}><option value="pio">PlatformIO</option><option value="idf">idf.py</option></select></div></div>
            </>}
            {target.id === "desktop" && <Field p={{ k: "int", label: "Window scale", min: 1, max: 8, hint: "How many of the PC's pixels each one is" }} value={target.options.scale ?? 1} onChange={(v) => setOptions({ scale: v })} />}
        </section>
        <section><h3>Display</h3>
            <div className="field wide"><span className="label">Size</span><div className="parts four">
                <label><span>Width</span><NumberField value={display.width} p={{ min: 8, max: 2048 }} onChange={(v) => setDisplay({ width: v }, "w")} /></label>
                <label><span>Height</span><NumberField value={display.height} p={{ min: 8, max: 2048 }} onChange={(v) => setDisplay({ height: v }, "h")} /></label>
                <button type="button" className="small" onClick={() => setDisplay(swapped)}>Turn</button>
            </div></div>
            <div className="field"><label htmlFor="sizes">Common sizes</label><div><select id="sizes" value="" onChange={(e) => { const [w, h] = e.target.value.split("x").map(Number); setDisplay({ width: w, height: h }); }}><option value="" disabled>Choose…</option>{SIZES.map(([w, h]) => <option key={`${w}x${h}`} value={`${w}x${h}`}>{w} × {h}</option>)}</select></div></div>
            <div className="field"><label htmlFor="format">{display.custom.on ? "Drawn here as" : "Pixels"}</label><div><select id="format" value={format.id} onChange={(e) => setDisplay({ format: e.target.value })}>{FORMATS.map((f) => <option key={f.id} value={f.id}>{f.label}</option>)}</select></div></div>
            {format.cpp.includes("$e") && !display.custom.on && <div className="field"><label htmlFor="endian">Byte order</label><div><select id="endian" value={display.endian} onChange={(e) => setDisplay({ endian: e.target.value })}><option value="big">Big endian (most panels)</option><option value="little">Little endian</option></select></div></div>}
        </section>
        <section><h3>Palette, for e-paper and the like</h3>
            <div className="field"><label htmlFor="palettes">Begin with</label><div><select id="palettes" value="" onChange={(e) => { const p = PALETTES[Number(e.target.value)]; setDisplay({ format: p.format, palette: p.colors }); }}><option value="" disabled>Choose…</option>{PALETTES.map((p, i) => <option key={p.name} value={i}>{p.name}</option>)}</select></div></div>
            {colors.length > 0 && <ol className="palette" start="0">{colors.map((c, i) => <li key={i}><ColorField alpha={false} label={`Color ${i}`} value={c} onChange={(v) => setDisplay({ palette: colors.map((x, j) => j === i ? v : x) }, `c${i}`)} />
                {colors.length > 2 && i === colors.length - 1 && <button type="button" className="small" aria-label={`Remove color ${i}`} onClick={() => setDisplay({ palette: colors.slice(0, -1) })}>×</button>}</li>)}</ol>}
            {colors.length > 0 && colors.length < format.colors && <button type="button" className="small" onClick={() => setDisplay({ palette: [...colors, "#808080"] })}>Add a color</button>}
            {format.colors > 16 && <p className="hint">It begins as black and white. To use more, choose types of your own, below.</p>}
        </section>
        <section><h3>Types of your own</h3>
            <Field p={{ k: "bool", label: "Use my own", hint: "A pixel_type and palette_type that you write. The browser can't compile them, so it draws with the kind of pixel above" }} value={display.custom.on} onChange={(v) => setCustom({ on: v })} />
            {display.custom.on && <>
                {text("pixel_type", "pixel", "gfx::indexed_pixel<2>")}
                {text("palette_type", "palette", "my_epaper_palette", "Leave it empty if there's none")}
                {display.custom.palette && text("The palette is made with", "instance", "palette_type(my_colors)", "Leave it empty if it's made with nothing")}
                {text("Header to include", "include", "my_palette.hpp", "One of yours, that has them in it")}
            </>}
        </section>
    </div>;
};
export default ProjectPanel;
