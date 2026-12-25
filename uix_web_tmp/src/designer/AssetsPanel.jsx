// Fonts, pictures and icons
import { useEffect, useMemo, useRef, useState } from 'react';
import { ACCEPT, canBeIcon, describe, iconSize, store } from './assets';
import { NumberField, TextField } from './Fields';
import { nameError } from './model';

const FontPreview = ({ asset }) => {
    const [family, setFamily] = useState();
    useEffect(() => {
        if (asset.format !== "ttf") return;
        const bytes = store.bytes(asset.id), name = `designer_font_${asset.id}`;
        if (!bytes) return;
        const face = new FontFace(name, bytes.slice().buffer);
        let gone = false;
        face.load().then(() => { if (!gone) { document.fonts.add(face); setFamily(name); } }, () => { /* (gfx may still read it) */ });
        return () => { gone = true; document.fonts.delete(face); };
    }, [asset.id, asset.format]);
    return <span className="preview fontPreview" style={{ fontFamily: family }}>{family ? "Aa" : asset.format.toUpperCase()}</span>;
};
const Preview = ({ asset }) => {
    if (asset.kind === "font") return <FontPreview asset={asset} />;
    const url = asset.format === "tvg" ? undefined : store.url(asset);
    return <span className="preview">{url ? <img src={url} alt="" draggable={false} /> : "TVG"}</span>;
};
const bytesText = (n) => n < 1024 ? `${n} bytes` : `${(n / 1024).toFixed(n < 10240 ? 1 : 0)} KB`;

let everyIcon;
const loadIcons = () => everyIcon ??= fetch(`${import.meta.env.BASE_URL}icons/icons.json`).then((r) => { if (!r.ok) throw new Error(); return r.json(); }).then((all) => Object.entries(all).flatMap(([name, icon]) =>
    Object.entries(icon.svg).map(([style, s]) => ({ name: style === "solid" ? name : `${name}_${style}`, label: icon.label, words: `${name} ${icon.label} ${icon.search?.terms?.join(" ") ?? ""}`.toLowerCase(), width: s.width, height: s.height, svg: s.raw.replace("<svg ", `<svg width="${s.width}" height="${s.height}" `) }))));
const IconPicker = ({ onPick, onClose }) => {
    const dialog = useRef(null), [icons, setIcons] = useState(), [failed, setFailed] = useState(false), [filter, setFilter] = useState("");
    useEffect(() => { dialog.current.showModal(); loadIcons().then(setIcons, () => { everyIcon = undefined; setFailed(true); }); }, []);
    const shown = useMemo(() => { const f = filter.trim().toLowerCase(); return (icons ?? []).filter((i) => i.words.includes(f)); }, [icons, filter]);
    return <dialog ref={dialog} className="iconPicker" onClose={onClose}>
        <h2>Add an icon</h2>
        <input type="text" aria-label="Find an icon" placeholder="Find: bell, arrow, wifi…" value={filter} onChange={(e) => setFilter(e.target.value)} autoFocus />
        {failed ? <p className="error">The icons couldn&apos;t be loaded</p> : !icons ? <p className="hint">Loading…</p> : <p className="hint">{shown.length === 0 ? "There are none like that" : shown.length > 240 ? `The first 240 of ${shown.length}` : `${shown.length} icons`}</p>}
        <div className="icons">{shown.slice(0, 240).map((i) => <button type="button" key={i.name} title={i.label} onClick={() => { onPick(i); dialog.current.close(); }}><img alt={i.label} src={`data:image/svg+xml,${encodeURIComponent(i.svg)}`} /></button>)}</div>
        <button type="button" onClick={() => dialog.current.close()}>Close</button>
    </dialog>;
};

const AssetsPanel = ({ project, change, onFiles, addIcon, makeIcon, remove, errors }) => {
    const input = useRef(null), [picking, setPicking] = useState(false);
    const edit = (id, c, key) => change((p) => ({ ...p, assets: p.assets.map((a) => a.id === id ? { ...a, ...c } : a) }), key && `asset${id}${key}`);
    return <div className="assets">
        <div className="row">
            <button type="button" className="small" onClick={() => input.current.click()}>Add files</button>
            <button type="button" className="small" onClick={() => setPicking(true)}>Add an icon</button>
            <input ref={input} type="file" multiple hidden accept={ACCEPT} onChange={(e) => { onFiles([...e.target.files]); e.target.value = ""; }} />
            <span className="hint">Or drop them anywhere here: TTF, OTF, VLW, FON, PNG, JPEG, SVG, TVG. Drag one onto the screen to use it.</span>
        </div>
        <ul>{project.assets.map((a) => <li key={a.id} draggable onDragStart={(e) => { if (e.target.closest?.("input")) return e.preventDefault(); e.dataTransfer.setData("application/x-uix-asset", String(a.id)); e.dataTransfer.effectAllowed = "copy"; }}>
            <Preview asset={a} />
            <div>
                <TextField label="Name" value={a.name} check={(t) => nameError(project, t, a.id)} onChange={(t) => edit(a.id, { name: t })} />
                <span className="hint">{a.kind === "icon" ? `icon, ${iconSize(a).width} × ${a.height}, ${bytesText(Math.ceil(iconSize(a).width * a.height * a.bits / 8))}` : `${describe(a)}, ${a.width ? `${a.width} × ${a.height}, ` : ""}${bytesText(store.bytes(a.id)?.length ?? 0)}`}</span>
                {a.kind === "icon" && <span className="row">
                    <label className="inline">Height <NumberField value={a.height} p={{ min: 1, max: 512 }} onChange={(v) => edit(a.id, { height: v }, "h")} /></label>
                    <label className="inline">Bits <select value={a.bits} onChange={(e) => edit(a.id, { bits: Number(e.target.value) })}>{[1, 2, 4, 8].map((b) => <option key={b}>{b}</option>)}</select></label>
                </span>}
                {errors[a.id] && <span className="error">gfx can&apos;t read it (error {errors[a.id]})</span>}
                <span className="row">
                    {canBeIcon(a) && <button type="button" className="small" onClick={() => makeIcon(a)}>Make an icon of it</button>}
                    <button type="button" className="small" onClick={() => remove(a)}>Remove</button>
                </span>
            </div>
        </li>)}</ul>
        {picking && <IconPicker onPick={addIcon} onClose={() => setPicking(false)} />}
    </div>;
};
export default AssetsPanel;
