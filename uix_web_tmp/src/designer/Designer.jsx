import { lazy, Suspense, useCallback, useEffect, useMemo, useRef, useState } from 'react';
import logo from '../assets/logo.svg';
import './designer.css';
import Surface from './Surface';
import AssetsPanel from './AssetsPanel';
import ProjectPanel from './ProjectPanel';
import { DownloadProject, NewProject } from './ProjectDialogs';
import Loading from '../components/Loading';
import Themes from './Themes';
import { Events, Properties } from './Properties';
import { TextField } from './Fields';
import { fromFile, readFile, store, toFile } from './assets';
import { absolute, addNode, cloneInto, emptyProject, findNode, forget, freeName, makeNode, makeScreen, removeNodes, toName, topmost, updateNode, updateNodes } from './model';
import { CONTROLS, defaultHandler, GROUPS, schemaOf } from './schema';
import { generate, projectNameError, zipProject } from './generator';
import { loadLast, saveLast } from './saved';
import { useProject } from './useProject';

// (it colors code, which is a lot of JavaScript to wait for before anybody's asked to see some)
const CodePanel = lazy(() => import('./CodePanel'));
const saveAs = (name, data, type) => {
    const url = URL.createObjectURL(new Blob([data], { type })), a = document.createElement("a");
    a.href = url;
    a.download = name;
    a.click();
    setTimeout(() => URL.revokeObjectURL(url), 1000);
};
const ZOOMS = [0.5, 1, 1.5, 2, 3, 4, 6];
const Tabs = ({ tabs, value, onChange, label }) => <div className="tabs" role="tablist" aria-label={label}>{tabs.map(([id, text]) => <button type="button" role="tab" key={id} aria-selected={id === value} onClick={() => onChange(id)}>{text}</button>)}</div>;

const Outline = ({ node, screenId, selection, select }) => <li>
    <button type="button" aria-current={selection.includes(node.id) ? "true" : undefined} onClick={(e) => select(e.ctrlKey || e.metaKey ? [node.id, ...selection.filter((i) => i !== node.id && i !== screenId)] : [node.id])}>{node.name}<span className="hint">{node.id === screenId ? "screen" : schemaOf(node).label.toLowerCase()}{node.visible ? "" : ", hidden"}</span></button>
    {node.children.length > 0 && <ul>{node.children.map((c) => <Outline key={c.id} {...{ node: c, screenId, selection, select }} />)}</ul>}
</li>;

const Designer = () => {
    const { project, change, undo, redo, canUndo, canRedo, open } = useProject(emptyProject);
    const [dialog, setDialog] = useState();
    const [ready, setReady] = useState(false), [session, setSession] = useState(0);
    const [screenId, setScreen] = useState(2), [selection, setSelection] = useState([2]);
    const [tool, setTool] = useState(null), [zoom, setZoom] = useState(2), [using, setUsing] = useState(false);
    const [scrolls, setScrolls] = useState({}), [assetsVersion, setAssetsVersion] = useState(0);
    const [right, setRight] = useState("properties"), [bottom, setBottom] = useState("assets");
    const [trouble, setTrouble] = useState({ controls: {}, assets: {} }), [log, setLog] = useState([]), [notice, setNotice] = useState();
    const clipboard = useRef([]), file = useRef(null);

    const screen = project.screens.find((s) => s.id === screenId) ?? project.screens[0];
    const nodes = useMemo(() => {
        const list = selection.map((id) => findNode(project, id)).filter((f) => f && f.screen.id === screen.id).map((f) => f.node);
        return list.length ? list : [screen];
    }, [project, selection, screen]);
    const select = useCallback((ids) => { setSelection(ids); setRight((r) => r === "events" && ids.length === 1 ? r : r === "events" || r === "properties" ? "properties" : ids[0] === undefined ? r : "properties"); }, []);
    const goTo = useCallback((id) => { setScreen(id); setSelection([id]); setScrolls({}); }, []);

    // ---- opening and keeping ----
    const start = useCallback((p) => {
        open(p);
        setSession((n) => n + 1);
        goTo(p.screens[0].id);
        setUsing(false);
    }, [open, goTo]);
    useEffect(() => {
        let gone = false;
        (async () => {
            try {
                const last = await loadLast();
                if (last && !gone) start(fromFile(last));
                else if (!gone) setDialog("first");
            } catch { /* there's nothing kept, or it can't be read, so it's a new one */ }
            try { await store.defaultFont(); } catch (e) { setNotice(e.message); }
            if (!gone) setReady(true);
        })();
        return () => { gone = true; };
    }, [start]);
    useEffect(() => {
        if (!ready) return;
        const t = setTimeout(() => saveLast(toFile(project)).catch(() => setNotice("This browser won't keep your work. Save the project to a file")), 800);
        return () => clearTimeout(t);
    }, [project, ready]);
    useEffect(() => { if (ready) store.prepare(project.assets).then((made) => made && setAssetsVersion((v) => v + 1), (e) => setNotice(e.message)); }, [project.assets, ready]);
    useEffect(() => { if (!notice) return; const t = setTimeout(() => setNotice(undefined), 8000); return () => clearTimeout(t); }, [notice]);

    // ---- changes ----
    const insert = useCallback((type, parentId, area, props) => {
        const parent = absolute(project, parentId, scrolls), s = scrolls[parentId] ?? { x: 0, y: 0 }, size = schemaOf({ type }).size;
        const node = makeNode(project, type, { x: area.x - parent.x + s.x, y: area.y - parent.y + s.y, w: area.w ?? size[0], h: area.h ?? size[1] });
        Object.assign(node.props, props);
        change((p) => addNode(p, parentId, node));
        select([node.id]);
        return node;
    }, [project, scrolls, change, select]);
    const insertInMiddle = (type) => {
        const into = schemaOf(nodes[0]).container ? nodes[0] : screen, b = absolute(project, into.id, scrolls), [w, h] = schemaOf({ type }).size;
        // (a few in a row aren't right on top of each other)
        const by = into.children.length % 6 * 8;
        insert(type, into.id, { x: Math.round(b.x + Math.max(0, (b.w - w) / 2)) + by, y: Math.round(b.y + Math.max(0, (b.h - h) / 2)) + by });
    };
    const setBounds = (p, id, f) => updateNode(p, id, (n) => ({ ...n, bounds: f(n.bounds) }));
    const move = useCallback((ids, dx, dy, target) => change((p) => {
        const from = findNode(p, ids[0]).parent.id;
        if (target === undefined || target === from) return ids.reduce((q, id) => setBounds(q, id, (b) => ({ ...b, x: b.x + dx, y: b.y + dy })), p);
        // into something else: they stay where they are on the screen
        const to = absolute(p, target, scrolls), s = scrolls[target] ?? { x: 0, y: 0 };
        const moved = ids.map((id) => { const b = absolute(p, id, scrolls), n = findNode(p, id).node; return { ...n, bounds: { ...n.bounds, x: b.x + dx - to.x + s.x, y: b.y + dy - to.y + s.y } }; });
        return updateNode(removeNodes(p, ids), target, (n) => ({ ...n, children: [...n.children, ...moved] }));
    }), [change, scrolls]);
    const chosen = nodes.filter((n) => n.id !== screen.id);
    const remove = () => { if (chosen.length) { const parent = findNode(project, chosen[0].id).parent.id; change((p) => removeNodes(p, chosen.map((n) => n.id))); select([parent]); } };
    const copy = () => { clipboard.current = topmost(project, chosen.map((n) => n.id)).map((id) => findNode(project, id).node); };
    const paste = (list = clipboard.current) => {
        if (!list.length) return;
        const at = nodes[0], into = schemaOf(at).container && !list.includes(at) ? at.id : findNode(project, at.id).parent?.id ?? screen.id;
        const made = cloneInto(project, into, list, 8, 8);
        change(() => made.project);
        select(made.ids);
    };
    const nudge = (dx, dy, size) => change((p) => (size ? chosen.map((n) => n.id) : topmost(p, chosen.map((n) => n.id))).reduce((q, id) => setBounds(q, id, (b) => size ? { ...b, w: Math.max(1, b.w + dx), h: Math.max(1, b.h + dy) } : { ...b, x: b.x + dx, y: b.y + dy }), p), `nudge${size}${selection}`);
    // to the front, or the back, of what they're in
    const order = (front) => change((p) => chosen.reduce((q, n) => { const { parent } = findNode(q, n.id), node = findNode(q, n.id).node, rest = parent.children.filter((c) => c.id !== n.id); return updateNode(q, parent.id, (x) => ({ ...x, children: front ? [...rest, node] : [node, ...rest] })); }, p));
    // lines them up with the first that was selected
    const arrange = (how) => change((p) => {
        const boxes = chosen.map((n) => ({ id: n.id, ...absolute(p, n.id) })), [a] = boxes;
        const to = { left: (b) => [a.x - b.x, 0], center: (b) => [Math.round(a.x + a.w / 2 - b.x - b.w / 2), 0], right: (b) => [a.x + a.w - b.x - b.w, 0], top: (b) => [0, a.y - b.y], middle: (b) => [0, Math.round(a.y + a.h / 2 - b.y - b.h / 2)], bottom: (b) => [0, a.y + a.h - b.y - b.h] }[how];
        if (to) return boxes.reduce((q, b) => setBounds(q, b.id, (n) => ({ ...n, x: n.x + to(b)[0], y: n.y + to(b)[1] })), p);
        if (how === "width" || how === "height") return boxes.reduce((q, b) => setBounds(q, b.id, (n) => how === "width" ? { ...n, w: a.w } : { ...n, h: a.h }), p);
        // the same gap between each
        const [k, n] = how === "across" ? ["x", "w"] : ["y", "h"], sorted = boxes.toSorted((x, y) => x[k] - y[k]), last = sorted.at(-1);
        const gap = (last[k] + last[n] - sorted[0][k] - sorted.reduce((t, b) => t + b[n], 0)) / (sorted.length - 1);
        let next = sorted[0][k];
        return sorted.reduce((q, b) => { const by = Math.round(next) - b[k]; next += b[n] + gap; return setBounds(q, b.id, (m) => ({ ...m, [k]: m[k] + by })); }, p);
    });
    const key = (e) => {
        const ctrl = e.ctrlKey || e.metaKey, arrows = { ArrowLeft: [-1, 0], ArrowRight: [1, 0], ArrowUp: [0, -1], ArrowDown: [0, 1] }[e.key], letter = e.key.toLowerCase();
        const run = (f) => { e.preventDefault(); f(); };
        if (arrows && chosen.length) return run(() => { const by = ctrl ? 8 : 1; nudge(arrows[0] * by, arrows[1] * by, e.shiftKey); });
        if (e.key === "Delete" || e.key === "Backspace") return run(remove);
        // out to what it's in, as Visual Studio does
        if (e.key === "Escape" && chosen.length) return run(() => select([findNode(project, chosen[0].id).parent.id]));
        if (ctrl && letter === "c") return run(copy);
        if (ctrl && letter === "x") return run(() => { copy(); remove(); });
        if (ctrl && letter === "v") return run(() => paste());
        if (ctrl && letter === "d") return run(() => paste(topmost(project, chosen.map((n) => n.id)).map((id) => findNode(project, id).node)));
        if (ctrl && letter === "a") return run(() => select(screen.children.length ? screen.children.map((c) => c.id) : [screen.id]));
    };
    useEffect(() => {
        const shortcut = (e) => {
            if (!(e.ctrlKey || e.metaKey) || e.target.closest?.("input, textarea, .using")) return;
            const letter = e.key.toLowerCase();
            if (letter === "z" || letter === "y") { e.preventDefault(); (letter === "y" || e.shiftKey ? redo : undo)(); }
        };
        window.addEventListener("keydown", shortcut);
        return () => window.removeEventListener("keydown", shortcut);
    }, [undo, redo]);

    // ---- what's imported ----
    const addAsset = useCallback((asset, bytes) => {
        const made = { ...asset, id: project.nextId, name: freeName(project, toName(asset.name ?? asset.file.replace(/\.[^.]*$/, ""))) };
        store.put(made.id, bytes);
        change((p) => ({ ...p, nextId: Math.max(p.nextId, made.id + 1), assets: [...p.assets, made] }));
        return made;
    }, [project, change]);
    const addFiles = async (files, drop) => {
        const said = [];
        let p = project;
        const made = [];
        for (const f of files) {
            try {
                if (f.name.endsWith(".uix.json")) { start(fromFile(await f.text())); return; }
                const { asset, bytes, warnings } = await readFile(f);
                said.push(...warnings.map((w) => `${f.name}: ${w}`));
                const a = { ...asset, id: p.nextId, name: freeName(p, toName(f.name.replace(/\.[^.]*$/, ""))) };
                store.put(a.id, bytes);
                p = { ...p, nextId: a.id + 1, assets: [...p.assets, a] };
                made.push(a);
            } catch (e) { said.push(e.message); }
        }
        if (made.length) {
            // (what's been changed while they were being read is kept)
            change((q) => ({ ...q, nextId: Math.max(q.nextId, p.nextId), assets: [...q.assets, ...made] }));
            if (drop) made.forEach((a, i) => giveAsset(a, drop.node, { x: drop.at.x + i * 8, y: drop.at.y + i * 8 }));
            else setBottom("assets");
        }
        if (said.length) setNotice(said.join(". "));
    };
    // gives it to the control that it's dropped on, if that takes one, or else makes something to show it
    const giveAsset = (asset, node, at) => {
        const p = schemaOf(node).props.find((x) => x.k === asset.kind);
        if (p) return change((q) => updateNode(q, node.id, (n) => ({ ...n, props: { ...n.props, [p.n]: asset.id } })));
        if (asset.kind === "font") return;
        const into = schemaOf(node).container ? node.id : findNode(project, node.id).parent.id;
        const type = asset.kind === "icon" ? "icon_box" : "image_box";
        // as big as it is, if there's room
        const w = asset.kind === "icon" ? Math.round(asset.height * asset.ratio) : asset.width ?? 80, h = asset.height ?? 80, fit = Math.min(1, project.display.width / w, project.display.height / h);
        change((q) => { const parent = absolute(q, into, scrolls), s = scrolls[into] ?? { x: 0, y: 0 }, n = makeNode(q, type, { x: at.x - parent.x + s.x, y: at.y - parent.y + s.y, w: Math.max(1, Math.round(w * fit)), h: Math.max(1, Math.round(h * fit)) }); n.props[asset.kind] = asset.id; return addNode(q, into, n); });
    };
    const makeIcon = (a) => addAsset({ kind: "icon", format: a.format, file: a.file, name: `${a.name}_icon`, height: Math.min(32, a.height ?? 32), bits: 4, ratio: (a.width ?? 1) / (a.height ?? 1) }, store.bytes(a.id));
    const addIcon = (i) => addAsset({ kind: "icon", format: "svg", file: `${i.name}.svg`, name: `${i.name}_icon`, height: 24, bits: 4, ratio: i.width / i.height }, new TextEncoder().encode(i.svg));
    const removeAsset = (a) => change((p) => ({ ...forget(p, a.kind, a.id), assets: p.assets.filter((x) => x.id !== a.id) }));

    // ---- getting it out ----
    const checked = useMemo(() => { if (!ready) return []; try { return generate(project, { preview: true }).problems; } catch (e) { return [e.message]; } },
        // eslint-disable-next-line react-hooks/exhaustive-deps
        [project, ready, assetsVersion]);
    const problems = [
        ...Object.entries(trouble.controls).map(([id, text]) => ({ id: Number(id), text: `${findNode(project, Number(id))?.node.name}: ${text}` })),
        ...Object.keys(trouble.assets).map((id) => ({ text: `gfx can't read ${project.assets.find((a) => a.id === Number(id))?.file}` })),
        ...checked.map((text) => ({ text })),
    ];
    const download = async (update) => {
        try {
            await store.prepare(project.assets);
            const { bytes } = zipProject(project, { update });
            saveAs(`${project.name}${update ? "_changes" : ""}.zip`, bytes, "application/zip");
            if (problems.length) { setBottom("problems"); setNotice("It's been downloaded, but there are problems with it"); }
        } catch (e) { setNotice(e.message); }
    };
    const onProblems = useCallback((t) => setTrouble((was) => JSON.stringify(was) === JSON.stringify(t) ? was : t), []);
    const onEvent = useCallback((e) => setLog((l) => [{ ...e, at: performance.now() }, ...l].slice(0, 200)), []);
    const onScreen = useCallback((id) => { setScreen(id); setSelection([id]); }, []);
    const addScreen = () => { const id = project.nextId, name = freeName(project, "screen1"); change((p) => ({ ...p, nextId: id + 1, screens: [...p.screens, makeScreen(id, name)] })); goTo(id); };
    const removeScreen = () => { const rest = project.screens.filter((s) => s.id !== screen.id); change((p) => ({ ...forget(p, "screen", screen.id), screens: rest.map((s) => findNode(forget(p, "screen", screen.id), s.id).node) })); goTo(rest[0].id); };
    // (the usual event of a control, as a double-click on it makes in Visual Studio)
    const openHandler = (node) => {
        const [event] = schemaOf(node).events;
        if (event && !node.events[event]?.handler) change((p) => updateNode(p, node.id, (n) => ({ ...n, events: { ...n.events, [event]: { screen: 0, ...n.events[event], handler: defaultHandler(node, event) } } })));
        setSelection([node.id]);
        setRight("events");
    };
    const commands = { key, setBounds, update: updateNodes };
    const several = chosen.length > 1;
    const arrangeButton = (how, text, few = 2) => <button type="button" key={how} disabled={chosen.length < few} onClick={() => arrange(how)}>{text}</button>;

    return <div className="designer" onDragOver={(e) => { if (e.dataTransfer.types.includes("Files")) e.preventDefault(); }} onDrop={(e) => { if (!e.defaultPrevented && e.dataTransfer.files.length) { e.preventDefault(); addFiles([...e.dataTransfer.files]); } }}>
        <header>
            <a href={`${import.meta.env.BASE_URL}index.html`}><img src={logo} alt="UIX home" /></a>
            <div className="projectName"><TextField label="Project name" value={project.name} check={projectNameError} onChange={(t) => change((p) => ({ ...p, name: t }))} /></div>
            <button type="button" onClick={() => setDialog("new")}>New</button>
            <button type="button" onClick={() => file.current.click()}>Open</button>
            <button type="button" onClick={() => saveAs(`${project.name}.uix.json`, toFile(project), "application/json")}>Save</button>
            <input ref={file} type="file" hidden accept=".json" onChange={async (e) => { const [f] = e.target.files; e.target.value = ""; if (f) try { start(fromFile(await f.text())); } catch (x) { setNotice(x.message); } }} />
            <button type="button" disabled={using} onClick={() => setRight("project")} title="The platform, the size of the display, and its pixels">Project settings</button>
            <span className="gap" />
            <button type="button" disabled={!canUndo || using} onClick={undo}>Undo</button>
            <button type="button" disabled={!canRedo || using} onClick={redo}>Redo</button>
            <label className="inline">Zoom <select value={zoom} onChange={(e) => setZoom(Number(e.target.value))}>{ZOOMS.map((z) => <option key={z} value={z}>{z * 100}%</option>)}</select></label>
            <button type="button" className={using ? "try on" : "try"} aria-pressed={using} onClick={() => { setUsing(!using); setTool(null); setLog([]); setBottom(using ? "assets" : "events"); }}>{using ? "Stop" : "Try it"}</button>
            <span className="gap" />
            <button type="button" className="primary" onClick={() => setDialog("download")}>Download</button>
        </header>
        <aside className="left" inert={using}>
            <h2>Controls</h2>
            {GROUPS.map((g) => <section key={g}><h3>{g}</h3><div className="toolbox">{CONTROLS.filter((c) => c.group === g).map((c) => <button type="button" key={c.type} draggable aria-pressed={tool === c.type}
                title="Drag it to the screen, or click and draw it. Double-click puts one in the middle"
                onDragStart={(e) => { e.dataTransfer.setData("application/x-uix-control", c.type); e.dataTransfer.effectAllowed = "copy"; }}
                // (from the keyboard there's no drawing, so it goes in the middle)
                onClick={(e) => e.detail === 0 ? insertInMiddle(c.type) : e.detail === 1 && setTool(tool === c.type ? null : c.type)} onDoubleClick={() => { setTool(null); insertInMiddle(c.type); }}>{c.label}</button>)}</div></section>)}
            <h2>Outline</h2>
            <ul className="outline"><Outline node={screen} screenId={screen.id} selection={selection} select={select} /></ul>
        </aside>
        <main>
            <div className="screens">
                <Tabs label="Screens" tabs={project.screens.map((s) => [s.id, s.name])} value={screen.id} onChange={goTo} />
                <button type="button" className="small" disabled={using} onClick={addScreen}>Add a screen</button>
                {project.screens.length > 1 && <button type="button" className="small" disabled={using} onClick={removeScreen}>Remove {screen.name}</button>}
            </div>
            <div className="arrange" role="toolbar" aria-label="Arrange" inert={using}>
                <span>Align</span>{[["left", "Left"], ["center", "Center"], ["right", "Right"], ["top", "Top"], ["middle", "Middle"], ["bottom", "Bottom"]].map(([h, t]) => arrangeButton(h, t))}
                <span>Same</span>{arrangeButton("width", "Width")}{arrangeButton("height", "Height")}
                <span>Space</span>{arrangeButton("across", "Across", 3)}{arrangeButton("down", "Down", 3)}
                <span>Bring</span><button type="button" disabled={!chosen.length} onClick={() => order(true)}>To front</button><button type="button" disabled={!chosen.length} onClick={() => order(false)}>To back</button>
            </div>
            {!ready && <div className="surfaceRoom"><Loading>Opening your project</Loading></div>}
            {ready && <Surface key={session} {...{ project, screenId: screen.id, selection, select, change, insert, move, tool, setTool, zoom, using, scrolls, setScrolls, assetsVersion, onProblems, onEvent, onScreen, commands }}
                onOpen={openHandler} onFiles={addFiles} onAsset={(id, node, at) => giveAsset(project.assets.find((a) => a.id === id), node, at)} />}
            <p className="status hint">{using ? "You're using it: the mouse is a finger, and the keyboard works. Shift+Escape gives the keyboard back." : tool ? "Draw it on the screen, or click for its usual size. Escape forgets it." : several ? `${chosen.length} selected. They line up with ${nodes[0].name}, the first.` : "Hold Alt while you drag to stop it snapping. Arrow keys move, and with Shift they resize."}</p>
        </main>
        <aside className="right" inert={using}>
            <Tabs label="Settings" tabs={[["properties", "Properties"], ["events", "Events"], ["themes", "Themes"], ["project", "Project"]]} value={right} onChange={setRight} />
            {right === "properties" && <Properties {...{ project, nodes, screenId: screen.id, change, commands }} />}
            {right === "events" && <Events key={nodes[0].id} {...{ project, node: nodes[0], change, commands }} />}
            {right === "themes" && <Themes {...{ project, change }} />}
            {right === "project" && !dialog && <ProjectPanel {...{ project, change }} />}
        </aside>
        <footer>
            <Tabs label="More" tabs={[["assets", "Assets"], ["code", "Code"], ["events", "What happened"], ["problems", problems.length ? `Problems (${problems.length})` : "Problems"]]} value={bottom} onChange={setBottom} />
            {bottom === "assets" && ready && <AssetsPanel {...{ project, change, makeIcon, addIcon, errors: trouble.assets }} remove={removeAsset} onFiles={(f) => addFiles(f)} />}
            {bottom === "code" && ready && <Suspense fallback={<p className="hint">Loading…</p>}><CodePanel project={project} version={assetsVersion} /></Suspense>}
            {bottom === "events" && (log.length ? <ol className="log">{log.map((e) => <li key={`${e.at}${e.name}${e.type}`}><b>{e.name}</b> {e.type}{["value_changed", "release"].includes(e.type) ? ` ${e.value}` : ""}{e.handler && <code>{e.handler}()</code>}</li>)}</ol> : <p className="hint">Choose &quot;Try it&quot; and use the screen. What each control sends shows here.</p>)}
            {bottom === "problems" && (problems.length ? <ul className="log">{problems.map((p, i) => <li key={i}>{p.id ? <button type="button" className="small" onClick={() => { const f = findNode(project, p.id); if (f) { setScreen(f.screen.id); setSelection([p.id]); setRight("properties"); } }}>Show</button> : null} {p.text}</li>)}</ul> : <p className="hint">There are none.</p>)}
        </footer>
        {(dialog === "new" || dialog === "first") && <NewProject first={dialog === "first"} onClose={() => setDialog(undefined)} onCreate={async (p) => {
            setDialog(undefined);
            store.clear();
            try { await store.defaultFont(); } catch (e) { setNotice(e.message); }
            start(p);
        }} />}
        {dialog === "download" && <DownloadProject project={project} problems={problems.length} onClose={() => setDialog(undefined)} onDownload={(only) => { setDialog(undefined); download(only); }} />}
        {notice && <div className="notice" role="status">{notice}<button type="button" className="small" onClick={() => setNotice(undefined)}>Close</button></div>}
    </div>;
};
export default Designer;
