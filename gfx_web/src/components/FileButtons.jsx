import { downloadFiles } from './Download';

// The download and copy buttons that every generator ends with.
//   separate: true when there's a source file as well as the header
//   sourceExtension: ".c" or ".cpp"
//   generate: gives { header, source, headerName, sourceName }, or a promise of it
const FileButtons = ({ separate, sourceExtension, generate }) => {
    const headerOf = (f) => ({ name: f.headerName, text: f.header });
    const sourceOf = (f) => ({ name: f.sourceName, text: f.source });
    const download = async (choose) => {
        const files = await generate();
        if (files) downloadFiles(choose(files));
    }
    const copy = async (choose) => {
        const files = await generate();
        if (files) await navigator.clipboard.writeText(choose(files).text);
    }
    if (!separate) {
        return (<div className="fileButtons">
            <button className="primary" onClick={() => download((f) => [headerOf(f)])}>Download header file</button>
            <button onClick={() => copy(headerOf)}>Copy to clipboard</button>
        </div>);
    }
    return (<div className="fileButtons">
        <button className="primary" onClick={() => download((f) => [headerOf(f), sourceOf(f)])}>Download both files</button>
        <button onClick={() => download((f) => [headerOf(f)])}>Download header file</button>
        <button onClick={() => download((f) => [sourceOf(f)])}>Download {sourceExtension} file</button>
        <button onClick={() => copy(headerOf)}>Copy header to clipboard</button>
        <button onClick={() => copy(sourceOf)}>Copy {sourceExtension} to clipboard</button>
    </div>);
}
export default FileButtons;
