// Beginning a project, and getting it out
import { useEffect, useMemo, useRef, useState } from 'react';
import { TextField } from './Fields';
import ProjectPanel from './ProjectPanel';
import { emptyProject } from './model';
import { generate, projectNameError } from './generator';

const Dialog = ({ title, onClose, children }) => {
    const dialog = useRef(null);
    useEffect(() => { if (!dialog.current.open) dialog.current.showModal(); }, []);
    return <dialog ref={dialog} className="projectDialog" aria-label={title} onClose={onClose}><h1>{title}</h1>{children}</dialog>;
};
// first is for when there's no project yet, so there's nothing to lose
export const NewProject = ({ first, onCreate, onClose }) => {
    const [draft, setDraft] = useState(emptyProject);
    return <Dialog title="New project" onClose={onClose}>
        <p className="hint">You can change all of this later, under Project settings.{!first && " This takes the place of the project that's open, so save that first if you want it."}</p>
        <div className="properties scrolling">
            <div className="field"><label htmlFor="newName">Name</label><div><TextField id="newName" value={draft.name} check={projectNameError} onChange={(name) => setDraft((p) => ({ ...p, name }))} /></div></div>
            <ProjectPanel project={draft} change={(f) => setDraft(f)} />
        </div>
        <div className="buttons"><button type="button" onClick={onClose}>Cancel</button><button type="button" className="primary" onClick={() => onCreate(draft)}>Create project</button></div>
    </Dialog>;
};
export const DownloadProject = ({ project, problems, onDownload, onClose }) => {
    const yours = useMemo(() => { try { return generate(project, { preview: true }).files.filter((f) => f.yours && f.path !== "README.md").map((f) => f.path); } catch { return []; } }, [project]);
    return <Dialog title="Download" onClose={onClose}>
        {problems > 0 && <p className="error">{problems === 1 ? "There's a problem" : `There are ${problems} problems`} with this project. See Problems, at the bottom of the window.</p>}
        <section>
            <h2>The first time</h2>
            <p>Everything: a whole project, ready to build.</p>
            <button type="button" className="primary" onClick={() => onDownload(false)}>Download the whole project</button>
        </section>
        <section>
            <h2>After you&apos;ve changed the design</h2>
            <p>Only what the designer writes. Unzip it over the folder that you have already, and your own code isn&apos;t touched.</p>
            {yours.length > 0 && <p className="hint">It leaves these out, as they&apos;re yours: {yours.map((f, i) => <span key={f}>{i > 0 && ", "}<code>{f}</code></span>)}. If you&apos;ve named a new event handler since, write it in <code>ui_events.cpp</code> yourself.</p>}
            <button type="button" onClick={() => onDownload(true)}>Download only the changes</button>
        </section>
        <div className="buttons"><button type="button" onClick={onClose}>Cancel</button></div>
    </Dialog>;
};
