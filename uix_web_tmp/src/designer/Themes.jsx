// Themes of the project's own: one of uix's two, with changes
import { useState } from 'react';
import { Field, TextField } from './Fields';
import { forget, freeName, nameError } from './model';
import { STATES, STYLE_FIELDS } from './schema';

const hex = (...c) => `#${c.map((x) => x.toString(16).padStart(2, "0")).join("")}ff`;
// uix's own (uix_theme.hpp): background, border, foreground, accent, handle, border width, radius
const row = (bg, line, text, accent, handle, w, r) => ({
    background: hex(...bg), border: hex(...line), foreground: hex(...text), accent: hex(...accent), "handle.background": hex(...handle), "handle.border": hex(...accent), border_width: w, radius: r,
    "handle.border_width": w + 1, "handle.radius": 255, track_radius: 255, shadow_color: "#00000000", "shadow.offset": [0, 2], "shadow.blur": 6, "shadow.spread": 0, "shadow.inset": false
});
const BASE = {
    dark: {
        normal: row([44, 50, 60], [84, 94, 110], [240, 244, 248], [33, 150, 243], [250, 250, 250], 1, 6), pressed: row([25, 103, 170], [33, 150, 243], [255, 255, 255], [66, 170, 255], [200, 228, 255], 1, 6),
        disabled: row([32, 35, 41], [52, 57, 66], [104, 112, 124], [72, 82, 94], [112, 120, 132], 1, 6), focused: row([50, 60, 74], [255, 202, 40], [255, 255, 255], [66, 170, 255], [255, 236, 179], 2, 6),
        hovered: row([56, 64, 76], [110, 124, 144], [255, 255, 255], [66, 170, 255], [255, 255, 255], 1, 6)
    },
    light: {
        normal: row([228, 232, 238], [176, 184, 196], [28, 32, 38], [25, 118, 210], [255, 255, 255], 1, 6), pressed: row([173, 210, 247], [25, 118, 210], [10, 14, 20], [13, 92, 172], [236, 246, 255], 1, 6),
        disabled: row([240, 242, 245], [214, 219, 226], [160, 168, 178], [190, 198, 208], [248, 249, 251], 1, 6), focused: row([236, 240, 246], [230, 81, 0], [10, 14, 20], [13, 92, 172], [255, 243, 224], 2, 6),
        hovered: row([218, 225, 234], [140, 152, 170], [10, 14, 20], [13, 92, 172], [255, 255, 255], 1, 6)
    }
};
const Themes = ({ project, change }) => {
    const [chosen, setChosen] = useState(0), [state, setState] = useState("all");
    const theme = project.themes.find((t) => t.id === chosen) ?? project.themes[0];
    const add = () => {
        setChosen(project.nextId);
        change((p) => ({ ...p, nextId: p.nextId + 1, themes: [...p.themes, { id: p.nextId, name: freeName(p, "my_theme"), base: "dark", states: {} }] }));
    };
    const edit = (f, key) => change((p) => ({ ...p, themes: p.themes.map((t) => t.id === theme.id ? f(t) : t) }), key && `theme${theme.id}:${state}:${key}`);
    const states = state === "all" ? STATES : [state];
    const set = (name, v) => edit((t) => {
        const next = { ...t.states };
        for (const s of states) {
            next[s] = { ...next[s] };
            if (v === undefined) delete next[s][name];
            else next[s][name] = v;
        }
        return { ...t, states: next };
    }, name);
    return <div className="properties">
        <h2>Themes</h2>
        <p className="hint">How controls look in each state. Give one to a screen, and everything on it has it.</p>
        <div className="row">
            {project.themes.length > 0 && <select aria-label="Theme" value={theme.id} onChange={(e) => setChosen(Number(e.target.value))}>{project.themes.map((t) => <option key={t.id} value={t.id}>{t.name}</option>)}</select>}
            <button type="button" className="small" onClick={add}>New theme</button>
            {theme && <button type="button" className="small" onClick={() => change((p) => ({ ...forget(p, "theme", theme.id), themes: p.themes.filter((t) => t.id !== theme.id) }))}>Delete</button>}
        </div>
        {theme && <>
            <div className="field"><label htmlFor="themeName">Name</label><div><TextField id="themeName" value={theme.name} check={(t) => nameError(project, t, theme.id)} onChange={(t) => edit((x) => ({ ...x, name: t }))} /></div></div>
            <div className="field"><label htmlFor="themeBase">Begins as</label><div><select id="themeBase" value={theme.base} onChange={(e) => edit((t) => ({ ...t, base: e.target.value }))}><option value="dark">Dark</option><option value="light">Light</option></select></div></div>
            <div className="field"><label htmlFor="themeState">State</label><div><select id="themeState" value={state} onChange={(e) => setState(e.target.value)}><option value="all">All of them</option>{STATES.map((s) => <option key={s} value={s}>{s}</option>)}</select></div></div>
            {[...new Set(STYLE_FIELDS.map((f) => f.cat))].map((cat) => <section key={cat}><h3>{cat}</h3>
                {STYLE_FIELDS.filter((f) => f.cat === cat).map((f) => {
                    const values = states.map((s) => theme.states[s]?.[f.n]), v = values[0], isSet = values.some((x) => x !== undefined);
                    const mixed = values.some((x) => JSON.stringify(x) !== JSON.stringify(v)), base = BASE[theme.base][states[0]][f.n];
                    return <div key={f.n} className={isSet ? "themed set" : "themed"}>
                        {isSet ? <><Field p={{ ...f, hint: mixed ? "Different in some states" : undefined }} value={v ?? base} unset={null} onChange={(x) => set(f.n, x)} /><button type="button" className="small" onClick={() => set(f.n, undefined)}>Reset {f.label.toLowerCase()}</button></>
                            : <div className="field"><span className="label">{f.label}</span><div><button type="button" className="small" onClick={() => set(f.n, base)}>Change</button></div></div>}
                    </div>;
                })}
            </section>)}
        </>}
    </div>;
};
export default Themes;
