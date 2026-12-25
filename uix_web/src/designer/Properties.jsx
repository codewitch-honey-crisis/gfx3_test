// What's selected: its properties, and its events
import { Field, NumberField, TextField } from './Fields';
import { nameError } from './model';
import { defaultHandler, propOf, schemaOf } from './schema';

const categories = (props) => [...new Set(props.map((p) => p.cat))];
const words = (s) => { const t = s.replaceAll("_", " "); return t[0].toUpperCase() + t.slice(1); };

export const Properties = ({ project, nodes, screenId, change, commands, measured }) => {
    const [node] = nodes, isScreen = node.id === screenId, many = nodes.length > 1, ids = nodes.map((n) => n.id);
    // (with several selected, it's what they all have)
    const props = schemaOf(node).props.filter((p) => nodes.every((n) => schemaOf(n).props.some((q) => q.n === p.n && q.k === p.k)) && !(isScreen && p.n === "framed"));
    const set = (f, key) => change((p) => commands.update(p, ids, f), `${ids}:${key}`);
    const setProp = (name) => (v) => set((n) => ({ ...n, props: { ...n.props, [name]: v } }), name);
    const setBound = (k) => (v) => set((n) => ({ ...n, bounds: { ...n.bounds, [k]: v } }), k);
    return <div className="properties">
        <h2>{many ? `${nodes.length} controls` : isScreen ? "Screen" : schemaOf(node).label}</h2>
        {!many && <div className="field"><label htmlFor="controlName">Name</label><div><TextField id="controlName" value={node.name} check={(t) => nameError(project, t, node.id)} onChange={(t) => set((n) => ({ ...n, name: t }))} /></div></div>}
        {!isScreen && <div className="field wide"><span className="label">Position and size</span><div className="parts four">
            {[["x", "Left"], ["y", "Top"], ["w", "Width"], ["h", "Height"]].map(([k, label]) => <label key={k}><span>{label}</span>
                <NumberField value={measured?.[node.id]?.[k] ?? node.bounds[k]} p={k === "w" || k === "h" ? { min: 1, max: 32767 } : {}} onChange={setBound(k)} /></label>)}
        </div></div>}
        {categories(props).map((cat) => <section key={cat}><h3>{cat}</h3>
            {props.filter((p) => p.cat === cat).map((p) => <Field key={`${node.id}${p.n}`} p={p} value={propOf(node, p.n)} assets={project.assets} onChange={setProp(p.n)} unset={p.n === "background" ? "See-through" : "From the theme"} />)}
        </section>)}
        <section><h3>State</h3>
            <div className="field"><label htmlFor="controlTheme">Theme</label><div><select id="controlTheme" value={node.theme} onChange={(e) => set((n) => ({ ...n, theme: Number(e.target.value) }))}>
                <option value="0">{isScreen ? "None (dark)" : "From what it's in"}</option><option value="-1">Dark</option><option value="-2">Light</option>
                {project.themes.map((t) => <option key={t.id} value={t.id}>{t.name}</option>)}</select></div></div>
            {!isScreen && <>
                <Field p={{ k: "bool", label: "Visible" }} value={node.visible} onChange={(v) => set((n) => ({ ...n, visible: v }))} />
                <Field p={{ k: "bool", label: "Enabled" }} value={node.enabled} onChange={(v) => set((n) => ({ ...n, enabled: v }))} />
            </>}
        </section>
    </div>;
};

export const Events = ({ project, node, change, commands }) => {
    const { events } = schemaOf(node);
    const set = (event, e) => change((p) => commands.update(p, [node.id], (n) => {
        const next = { ...n.events, [event]: { handler: "", screen: 0, ...n.events[event], ...e } };
        if (!next[event].handler && !next[event].screen) delete next[event];
        return { ...n, events: next };
    }));
    const check = (t) => t === "" ? undefined : !/^[A-Za-z_][A-Za-z0-9_]*$/.test(t) ? "Use letters, digits and underscores" : nameError(project, t);
    return <div className="properties">
        <h2>{node.name}</h2>
        {events.length === 0 ? <p className="hint">It only shows something, so it has no events.</p>
            : <p className="hint">Name a function, and it's made in <code>ui_events.cpp</code>. Double-click for the usual name.</p>}
        {events.map((event) => <section key={event}><h3>{words(event)}</h3>
            <div className="field"><label htmlFor={`h${event}`}>Handler</label><div><TextField id={`h${event}`} value={node.events[event]?.handler ?? ""} placeholder={defaultHandler(node, event)} check={check} onChange={(t) => set(event, { handler: t })}
                onDoubleClick={() => { if (!node.events[event]?.handler) set(event, { handler: defaultHandler(node, event) }); }} /></div></div>
            {event !== "paint" && !event.startsWith("key") && event !== "focus" && event !== "blur" && <div className="field"><label htmlFor={`s${event}`}>Go to</label><div><select id={`s${event}`} value={node.events[event]?.screen ?? 0} onChange={(e) => set(event, { screen: Number(e.target.value) })}>
                <option value="0">Stay here</option>{project.screens.map((s) => <option key={s.id} value={s.id}>{s.name}</option>)}</select></div></div>}
        </section>)}
    </div>;
};
