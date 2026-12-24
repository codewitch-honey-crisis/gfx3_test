import React, { useState, useRef, useEffect, useMemo } from 'react';
import { svgGeneratePreview, svgMakeIdentifier, svgIsValidIdentifier, svgBaseName } from './Svg2Gfx';
import { tvgToSvg, tvgIsTvg } from './Tvg2Svg';
import FileButtons from './FileButtons';
import GeneratedCode from './GeneratedCode';


const PREVIEW_LINES = 48;

const shownNote = (truncated, lines) => truncated ? `the first ${PREVIEW_LINES} of ${formatNumber(lines)} lines` : undefined;
const isSvgFile = (file) => {
    return file && (file.type === "image/svg+xml" || (file.name && file.name.toLowerCase().endsWith(".svg")));
}
const isTvgFile = (file) => {
    return file && file.name && file.name.toLowerCase().endsWith(".tvg");
}
const formatNumber = (n) => {
    return n.toLocaleString();
}
const formatDim = (v) => {
    return String(Number(v.toFixed(3)));
}
// "path 56, rect 24"
const formatCounts = (obj, order) => {
    const keys = order ? order.filter((k) => obj[k]) : Object.keys(obj).filter((k) => obj[k]);
    return keys.map((k) => `${k} ${formatNumber(obj[k])}`).join(", ");
}
const SEGMENT_ORDER = ["move", "line", "cubic", "quad", "arc", "close"];
const TVG_COMMAND_ORDER = ["fill polygon", "fill rectangles", "fill path", "draw lines", "draw line loop",
    "draw line strip", "draw line path", "outline fill polygon", "outline fill rectangles", "outline fill path", "text hint"];

const SvgGenerator = () => {

    const fileInput = useRef(null);
    const [file, setFile] = useState(undefined);
    // SVG markup to generate from: the file itself, or the SVG a TVG file was converted to
    const [svgText, setSvgText] = useState(undefined);
    // set when the file is a TinyVG: { info, warnings } from the conversion
    const [tvg, setTvg] = useState(undefined);
    const [pictureUrl, setPictureUrl] = useState("");
    const [loadError, setLoadError] = useState("");
    const [prefix, setPrefix] = useState("");
    const [ident, setIdent] = useState("");
    const [identEdited, setIdentEdited] = useState(false);
    const [dpiText, setDpiText] = useState("96");
    const [comments, setComments] = useState(true);
    const [genType, setGenType] = useState("GFX3");
    const [separate, setSeparate] = useState(false);

    // release the preview image URL when it changes or the page goes away
    useEffect(() => {
        return () => { if (pictureUrl) URL.revokeObjectURL(pictureUrl); };
    }, [pictureUrl]);

    const clearFile = (f, error) => {
        setFile(f);
        setSvgText(undefined);
        setTvg(undefined);
        setPictureUrl("");
        setLoadError(error);
    }
    const loadFile = (f) => {
        if (!f) return;
        setLoadError("");
        if (!isSvgFile(f) && !isTvgFile(f)) {
            clearFile(f, "Only SVG and TVG files are supported");
            return;
        }
        const reader = new FileReader();
        reader.onload = (evt) => {
            const data = evt.target.result;
            let text;
            let tvgResult;
            // go by the content, so a TinyVG file with an .svg name (or the other way around) still works
            if (tvgIsTvg(data)) {
                try {
                    tvgResult = tvgToSvg(data);
                } catch (err) {
                    clearFile(f, err.message || String(err));
                    return;
                }
                text = tvgResult.svg;
            } else if (isTvgFile(f)) {
                clearFile(f, "Not a valid TinyVG file");
                return;
            } else {
                text = new TextDecoder("utf-8").decode(data);
            }
            setFile(f);
            setSvgText(text);
            setTvg(tvgResult ? { info: tvgResult.info, warnings: tvgResult.warnings } : undefined);
            // an <img> never runs scripts inside the SVG, unlike inlining it into the page
            setPictureUrl(URL.createObjectURL(new Blob([text], { type: "image/svg+xml" })));
            // like the header generator, a new file gets a fresh identifier
            setIdent(svgMakeIdentifier(prefix + svgBaseName(f.name)));
            setIdentEdited(false);
        };
        reader.onerror = () => setLoadError("Could not read the file");
        reader.readAsArrayBuffer(f);
    }

    const handleFileChange = (e) => {
        if (e.target.files.length === 0) return;
        loadFile(e.target.files[0]);
    }
    const handleDropFiles = (e) => {
        e.preventDefault();
        if (!e.dataTransfer.files || e.dataTransfer.files.length === 0) return;
        if (fileInput.current) fileInput.current.files = e.dataTransfer.files;
        loadFile(e.dataTransfer.files[0]);
    }
    const handlePrefixChange = (e) => {
        const p = e.target.value;
        setPrefix(p);
        // the identifier follows the prefix until the user types their own
        if (!identEdited && file) setIdent(svgMakeIdentifier(p + svgBaseName(file.name)));
    }
    const handleIdentChange = (e) => {
        setIdent(e.target.value);
        setIdentEdited(e.target.value.length > 0);
    }

    const dpi = Number.parseFloat(dpiText);
    const dpiValid = Number.isFinite(dpi) && dpi > 0;
    const identValid = svgIsValidIdentifier(ident);

    // generation is synchronous and fast; it re-runs only when an input changes
    const result = useMemo(() => {
        if (!svgText || !file || !identValid || !dpiValid) return undefined;
        try {
            return svgGeneratePreview(svgText, {
                functionName: ident,
                sourceName: svgBaseName(file.name),
                dpi: dpi,
                comments: comments,
                outputType: genType,
                separate: separate,
                previewLines: PREVIEW_LINES,
            });
        } catch (err) {
            return { error: err.message || String(err) };
        }
    }, [svgText, file, ident, identValid, dpi, dpiValid, comments, genType, separate]);

    const hasCode = result && !result.error;

    const generateFiles = () => hasCode ? {
        header: result.fullCode, source: result.fullSource, headerName: `${ident}.hpp`, sourceName: `${ident}.cpp`
    } : undefined;

    const stats = hasCode ? result.stats : undefined;
    // warnings from the TVG to SVG conversion come first, then the code generator's
    const warnings = hasCode ? [...(tvg ? tvg.warnings : []), ...result.warnings] : [];
    return (
        <>
            <div id="drop-target" onDrop={handleDropFiles} className="dropTarget" onDragOver={(event) => event.preventDefault()}>
                {!file && (<p>Select or drag an SVG or TVG file here</p>)}
                <div>
                    <table className="options">
                        <tbody>
                            <tr>
                                <td colSpan={2}><input id="file" ref={fileInput} type="file" accept=".svg,.tvg,image/svg+xml" onChange={handleFileChange} /></td>
                            </tr>
                            {svgText && (<>
                                <tr>
                                    <td><label htmlFor="output">Output:</label></td>
                                    <td>
                                        <select id="output" value={genType} onChange={(e) => setGenType(e.target.value)}>
                                            <option value="GFX2">GFX 2.x</option>
                                            <option value="GFX3">GFX 3.x</option>
                                        </select>
                                    </td>
                                </tr>
                                <tr>
                                    <td><label htmlFor="separate">Separate .cpp file:</label></td>
                                    <td><input type="checkbox" id="separate" checked={separate} onChange={(e) => setSeparate(e.target.checked)} /></td>
                                </tr>
                                <tr>
                                    <td><label htmlFor="prefix">Prefix:</label></td>
                                    <td><input type="text" id="prefix" value={prefix} placeholder="e.g. draw_" onChange={handlePrefixChange} /></td>
                                </tr>
                                <tr>
                                    <td><label htmlFor="identifier">Identifier:</label></td>
                                    <td><input type="text" id="identifier" value={ident} onChange={handleIdentChange} /></td>
                                </tr>
                                <tr>
                                    <td><label htmlFor="dpi">DPI:</label></td>
                                    <td><input type="text" id="dpi" value={dpiText} size={6} onChange={(e) => setDpiText(e.target.value)} /></td>
                                </tr>
                                <tr>
                                    <td><label htmlFor="comments">Comments:</label></td>
                                    <td><input type="checkbox" id="comments" checked={comments} onChange={(e) => setComments(e.target.checked)} /></td>
                                </tr>
                            </>)}
                        </tbody>
                    </table>
                </div>
                {loadError && (<span className="error">Error: {loadError}</span>)}
                {svgText && (
                    <section className="details">
                        <h3>File details</h3>
                        <ul>
                            <li>Format: <span>{tvg ? "TinyVG" : "SVG"}</span>
                                {tvg && (<span className="detail"> ({tvg.info.colorEncoding}, {tvg.info.coordinateRange} units, 1/{formatNumber(Math.pow(2, tvg.info.scale))} scale)</span>)}
                            </li>
                            {file.type && (<li>MIME: <span>{file.type}</span></li>)}
                            <li>Size: <span>{formatNumber(file.size)} bytes</span></li>
                            {hasCode && (<>
                                <li>Dimensions: <span>{formatDim(result.width)}x{formatDim(result.height)}</span></li>
                                {tvg && (
                                    <li>TVG commands: <span>{formatNumber(Object.values(tvg.info.commands).reduce((a, b) => a + b, 0))}</span>
                                        <span className="detail"> ({formatCounts(tvg.info.commands, TVG_COMMAND_ORDER)}; {formatNumber(tvg.info.colors)} palette colors)</span>
                                    </li>)}
                                <li>Shapes: <span>{formatNumber(stats.shapes)}</span>
                                    {stats.shapes > 0 && (<span className="detail"> ({formatCounts(stats.byElement)})</span>)}
                                </li>
                                <li>Filled / stroked: <span>{formatNumber(stats.filled)} / {formatNumber(stats.stroked)}</span></li>
                                {stats.drawCalls > 0 && (
                                    <li>Path commands: <span>{formatNumber(stats.drawCalls)}</span>
                                        <span className="detail"> ({formatCounts(stats.segments, SEGMENT_ORDER)})</span>
                                    </li>)}
                                {stats.groups > 0 && (<li>Groups: <span>{formatNumber(stats.groups)}</span></li>)}
                                <li>Unique colors: <span>{formatNumber(stats.uniqueColors)}</span>
                                    {stats.namedColors > 0 && (<span className="detail"> ({formatNumber(stats.namedColors)} with gfx names)</span>)}
                                </li>
                                {stats.gradients > 0 && (
                                    <li>Gradients: <span>{formatNumber(stats.gradients)} defined</span>
                                        <span className="detail"> ({formatNumber(stats.gradientFills)} fills, {formatNumber(stats.gradientStrokes)} strokes use one)</span>
                                    </li>)}
                                {stats.dashedStrokes > 0 && (<li>Dashed strokes: <span>{formatNumber(stats.dashedStrokes)}</span></li>)}
                                {stats.cssRules > 0 && (<li>CSS rules: <span>{formatNumber(stats.cssRules)}</span></li>)}
                                <li>Elements: <span>{formatNumber(stats.elements)}</span>
                                    {stats.skippedElements > 0 && (<span className="detail"> ({formatNumber(stats.skippedElements)} unsupported, skipped)</span>)}
                                </li>
                                <li>Output: <span>{formatNumber(stats.codeLines)} lines, {formatNumber(stats.codeBytes)} bytes</span></li>
                                <li>Routine: <span>{result.functionName}(destination, location, transform)</span></li>
                            </>)}
                        </ul>
                    </section>
                )}
                {svgText && (<>
                    {hasCode && (<FileButtons separate={separate} sourceExtension=".cpp" generate={generateFiles} />)}
                    {!identValid && (<span className="error">Error: Invalid identifier</span>)}
                    {identValid && !dpiValid && (<span className="error">Error: DPI must be a positive number</span>)}
                    {result && result.error && (<span className="error">Error: {result.error}</span>)}
                </>)}
            </div>
            {warnings.length > 0 && (
                <section className="warnings">
                    <h3>Warnings ({warnings.length})</h3>
                    <ul>
                        {warnings.map((w, i) => (<li key={i}>{w}</li>))}
                    </ul>
                </section>
            )}
            {pictureUrl && (
                <div className="picture">
                    <img id="picture" src={pictureUrl} alt={file ? file.name : "SVG/TVG preview"}
                        width={hasCode ? Math.max(1, Math.ceil(result.width)) : undefined}
                        height={hasCode ? Math.max(1, Math.ceil(result.height)) : undefined} />
                </div>
            )}
            {hasCode && (<GeneratedCode language="cpp"
                header={result.code} headerName={`${ident}.hpp`} headerNote={shownNote(result.truncated, result.codeLines)}
                source={separate ? result.source : undefined} sourceName={`${ident}.cpp`} sourceNote={shownNote(result.sourceTruncated, result.sourceLines)} />)}
        </>
    );
};

export default SvgGenerator;
