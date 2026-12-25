// The editors for each kind of property
import { useEffect, useId, useState } from 'react';
import { channels, withAlpha } from './colors';
import { isVector } from './assets';
import { FITS, isGradient } from './schema';

const clamp = (v, p) => Math.max(p.min ?? -32768, Math.min(p.max ?? 32767, v));
// (what's being typed isn't always a number yet)
export const NumberField = ({ value, onChange, p = {}, label, id }) => {
    const [text, setText] = useState(String(value));
    useEffect(() => { setText((t) => Number(t) === value && t.trim() !== "" ? t : String(value)); }, [value]);
    return <input id={id} type="number" aria-label={label} value={text} min={p.min} max={p.max} step="1"
        onChange={(e) => {
            setText(e.target.value);
            const v = Number(e.target.value);
            if (e.target.value.trim() !== "" && Number.isInteger(v) && v === clamp(v, p)) onChange(v);
        }}
        onBlur={() => {
            const v = Math.round(Number(text));
            const to = text.trim() === "" || Number.isNaN(v) ? value : clamp(v, p);
            setText(String(to));
            if (to !== value) onChange(to);
        }} />;
};
export const TextField = ({ value, onChange, check, id, label, placeholder, onDoubleClick }) => {
    const [text, setText] = useState(value), [error, setError] = useState();
    useEffect(() => { setText(value); setError(undefined); }, [value]);
    const finish = () => {
        if (text === value) return setError(undefined);
        const e = check?.(text);
        setError(e);
        if (!e) onChange(text);
    };
    return <>
        <input id={id} type="text" aria-label={label} value={text} placeholder={placeholder} spellCheck="false" autoComplete="off" aria-invalid={!!error} onDoubleClick={onDoubleClick}
            onChange={(e) => { setText(e.target.value); if (error) setError(check?.(e.target.value)); }} onBlur={finish}
            onKeyDown={(e) => { if (e.key === "Enter") finish(); if (e.key === "Escape") { setText(value); setError(undefined); } }} />
        {error && <span className="error fieldError" role="alert">{error}</span>}
    </>;
};
export const ColorField = ({ value, onChange, label, alpha = true }) => {
    const [hex, setHex] = useState(value);
    useEffect(() => setHex(value), [value]);
    return <span className="colorField">
        <input type="color" aria-label={label} value={value.slice(0, 7)} onChange={(e) => onChange(alpha ? e.target.value + value.slice(7) : e.target.value)} />
        <input type="text" className="hex" aria-label={`${label}, in hexadecimal`} value={hex} spellCheck="false"
            onChange={(e) => {
                setHex(e.target.value);
                const m = /^#?([0-9a-f]{6})([0-9a-f]{2})?$/i.exec(e.target.value.trim());
                if (m) onChange(`#${m[1].toLowerCase()}${alpha ? (m[2] ?? "ff").toLowerCase() : ""}`);
            }} onBlur={() => setHex(value)} />
        {alpha && <input type="range" min="0" max="255" aria-label={`${label}, how solid`} title={`Opacity ${Math.round(channels(value)[3] / 2.55)}%`} value={channels(value)[3]} onChange={(e) => onChange(withAlpha(value, Number(e.target.value)))} />}
    </span>;
};
const PaintField = ({ value, onChange, label, unset = "Not set", first = "#808080ff" }) => {
    const kind = value === null ? "none" : isGradient(value) ? "gradient" : "color";
    const start = value === null ? first : isGradient(value) ? value.stops[0].color : value;
    const pick = (k) => onChange(k === "none" ? null : k === "color" ? start : { fit: "down", stops: [{ at: 0, color: start }, { at: 100, color: "#000000ff" }] });
    const stop = (i, change) => onChange({ ...value, stops: value.stops.map((s, j) => j === i ? { ...s, ...change } : s).sort((a, b) => a.at - b.at) });
    return <span className="paintField">
        <select aria-label={`${label}, kind`} value={kind} onChange={(e) => pick(e.target.value)}>
            {unset && <option value="none">{unset}</option>}<option value="color">Color</option><option value="gradient">Gradient</option>
        </select>
        {kind === "color" && <ColorField label={label} value={value} onChange={onChange} />}
        {kind === "gradient" && <>
            <select aria-label={`${label}, direction`} value={value.fit} onChange={(e) => onChange({ ...value, fit: e.target.value })}>{FITS.map((f) => <option key={f}>{f}</option>)}</select>
            {value.stops.map((s, i) => <span key={i} className="stop">
                <NumberField label={`Stop ${i + 1}, percent`} value={s.at} p={{ min: 0, max: 100 }} onChange={(v) => stop(i, { at: v })} />
                <ColorField label={`Stop ${i + 1}`} value={s.color} onChange={(c) => stop(i, { color: c })} />
                {value.stops.length > 2 && <button type="button" className="small" aria-label={`Remove stop ${i + 1}`} onClick={() => onChange({ ...value, stops: value.stops.filter((_, j) => j !== i) })}>×</button>}
            </span>)}
            {value.stops.length < 6 && <button type="button" className="small" onClick={() => onChange({ ...value, stops: [...value.stops, { ...value.stops.at(-1), at: 100 }] })}>Add a stop</button>}
        </>}
    </span>;
};
const LinesField = ({ value, onChange }) => {
    const set = (i, change) => onChange(value.map((l, j) => j === i ? { ...l, ...change } : l));
    return <span className="paintField">
        {value.map((l, i) => <span key={i} className="stop">
            <NumberField label={`Line ${i + 1}, samples`} value={l.samples} p={{ min: 2, max: 2000 }} onChange={(v) => set(i, { samples: v })} />
            <ColorField label={`Line ${i + 1}`} value={l.color} onChange={(c) => set(i, { color: c })} />
            <button type="button" className="small" aria-label={`Remove line ${i + 1}`} onClick={() => onChange(value.filter((_, j) => j !== i))}>×</button>
        </span>)}
        {value.length < 4 && <button type="button" className="small" onClick={() => onChange([...value, { color: "#1e88e5ff", samples: value[0]?.samples ?? 61 }])}>Add a line</button>}
    </span>;
};
// p is from schema.js. assets are the project's
export const Field = ({ p, value, onChange, assets = [], unset }) => {
    const id = useId();
    let field;
    const wide = ["paint", "color", "lines", "graph_lines"].includes(p.k) || (p.k === "text" && p.multi);
    switch (p.k) {
        case "int": field = <NumberField id={id} value={value} p={p} onChange={onChange} />; break;
        case "bool": field = <input id={id} type="checkbox" checked={value} onChange={(e) => onChange(e.target.checked)} />; break;
        case "text": field = <textarea id={id} rows={Math.min(4, value.split("\n").length)} value={value} onChange={(e) => onChange(e.target.value)} />; break;
        case "lines": field = <textarea id={id} rows={Math.min(8, value.split("\n").length + 1)} value={value} placeholder="One on each line" onChange={(e) => onChange(e.target.value)} />; break;
        case "enum":
            field = p.n === "text_justify"
                ? <span className="justify" role="radiogroup" aria-label={p.label}>{p.options.map(([text], i) => <button type="button" key={i} role="radio" aria-checked={i === value} aria-label={text} title={text} onClick={() => onChange(i)} />)}</span>
                : <select id={id} value={value} onChange={(e) => onChange(Number(e.target.value))}>{p.options.map(([text], i) => <option key={i} value={i}>{text}</option>)}</select>;
            break;
        case "ints": field = <span className="parts">{p.parts.map((part, i) => <label key={part}><span>{part}</span><NumberField value={value[i]} p={{ min: -32768, max: 32767 }} onChange={(v) => onChange(value.map((x, j) => j === i ? v : x))} /></label>)}</span>; break;
        case "bools": field = <span className="parts">{p.parts.map((part, i) => <label key={part} className="tick"><input type="checkbox" checked={value[i]} onChange={(e) => onChange(value.map((x, j) => j === i ? e.target.checked : x))} />{part}</label>)}</span>; break;
        case "font": case "icon": case "image": {
            const list = assets.filter((a) => a.kind === p.k);
            field = <select id={id} value={value} onChange={(e) => onChange(Number(e.target.value))}><option value="0">{list.length ? "None" : `None (add one under Assets)`}</option>{list.map((a) => <option key={a.id} value={a.id}>{a.name}{p.k === "icon" ? "" : isVector(a) ? " (vector)" : " (raster)"}</option>)}</select>;
            break;
        }
        case "color":
            field = value === null ? <button type="button" className="small" onClick={() => onChange("#808080ff")}>Set a color</button>
                : <><ColorField label={p.label} value={value} onChange={onChange} />{unset !== null && <button type="button" className="small" onClick={() => onChange(null)}>Reset</button>}</>;
            break;
        case "paint": field = <PaintField label={p.label} value={value} onChange={onChange} unset={unset} />; break;
        case "graph_lines": field = <LinesField value={value} onChange={onChange} />; break;
        default: field = null;
    }
    return <div className={wide ? "field wide" : "field"}>
        <label htmlFor={id}>{p.label}</label>
        <div>{field}{p.zero && value === 0 && <span className="hint">0: {p.zero}</span>}{p.hint && <span className="hint">{p.hint}</span>}</div>
    </div>;
};
