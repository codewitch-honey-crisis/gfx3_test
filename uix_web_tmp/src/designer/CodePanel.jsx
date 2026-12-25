// What will be downloaded
import { useMemo, useState } from 'react';
import CodeBlock from '../components/CodeBlock';
import { generate } from './generator';

const LANGUAGES = { hpp: "cpp", cpp: "cpp", h: "cpp", txt: "cmake", yml: "yaml", ini: "ini", defaults: "ini" };
const CodePanel = ({ project, version }) => {
    const [path, setPath] = useState();
    const made = useMemo(() => { try { return generate(project, { preview: true }); } catch (e) { return { error: e.message, files: [] }; } },
        // (version changes when an icon's bitmap is ready)
        // eslint-disable-next-line react-hooks/exhaustive-deps
        [project, version]);
    const file = made.files.find((f) => f.path === path) ?? made.files.find((f) => f.path.endsWith("ui.cpp")) ?? made.files[0];
    if (!file) return <p className="error">{made.error}</p>;
    return <div className="codePanel">
        <ul>{made.files.map((f) => <li key={f.path}><button type="button" aria-current={f === file ? "true" : undefined} onClick={() => setPath(f.path)}>{f.path}</button>{f.yours && <span className="hint">yours</span>}</li>)}</ul>
        <CodeBlock language={LANGUAGES[file.path.split(".").pop()] ?? "cpp"}>{file.text}</CodeBlock>
    </div>;
};
export default CodePanel;
