import React, { useState, useRef } from 'react';
import { isGfxType, sourceExtension, toIdentifier } from './CGen';
import FileButtons from './FileButtons';
import GeneratedCode from './GeneratedCode';
import { generateHeaderFiles, gfx3TypeName, gfx3Warnings, hasFileExt, isText, isTrueType, jpgScaleDim } from './HeaderGen';
import { tvgDimensions, tvgRender } from './TinyVG'
import { fonLoad, fonMakeGlyph, fonGlyphCount } from './FonFont';
import { vlwLoad, vlwMakeGlyph, vlwGlyphCount } from './VlwFont';
const getIdentifier = (fileInfo) => {
    return toIdentifier(fileInfo.name);
}
const isValidIdentifer = (id) => {
    if(!id || !id.length || id.length===0) {
        return false;
    }
    const re = /^[A-Za-z_][A-Za-z0-9_]*$/;
    const matches = id.match(re);
    return (matches && matches.length>0)
}
const isSupportedImage = (fileinfo) => {
    const fileName = fileinfo.name.toLowerCase();
    const fileType = fileinfo.type;
    if (fileType == "image/jpeg" || fileType == "image/png" || fileType == "image/svg+xml") {
        return true;
    }
    if (fileName.endsWith(".jpg") || fileName.endsWith(".jpeg") || fileName.endsWith(".png") || fileName.endsWith(".svg") || fileName.endsWith(".tvg")) {
        return true;
    }
}
const isSupportedFont = (fileInfo) => {
    return hasFileExt(fileInfo, ".vlw") || hasFileExt(fileInfo, ".fon") ||
        isTrueType(fileInfo);
}
const isRasterFont = (fileInfo) => {
    return fileInfo && fileInfo.name && hasFileExt(fileInfo, ".vlw") || hasFileExt(fileInfo, ".fon");

}
const toUtf32 = function* (str) {
    for (const character of str) {
        let cp = character.codePointAt(0);
        if (cp >= 0xD800 && cp <= 0xDBFF) { // hi surrogate
            const cpl = character.codePointAt(1);
            if (!(cpl >= 0xDC00 && cpl <= 0xDFFF)) { // not a low surrogate
                throw new Error("Unicode stream error. Unterminated high surrogate");
            }
            const highValue = cp & 1023;
            const lowValue = cpl & 1023;
            const magicAdd = 65536;
            cp = (highValue << 10) | lowValue + magicAdd;
        }
        yield cp;
    }
}
const hasFontSizeAndUnits = (fsize,funits) => {
    if(!fsize || isNaN(fsize) || fsize===0) {
        return false;
    }
    if(!funits || (funits!="px" && funits!="em")) {
        return false;
    }
    return true;
}
const isSpecializedType = (fileInfo, size, units) => {
    if (hasFileExt(fileInfo, ".fon")) {
        return true;
    } else if (fileInfo.type === "image/jpeg") {
        return true;
    } else if (fileInfo.type === "image/png") {
        return true;
    } else if (hasFileExt(fileInfo, ".vlw")) {
        return true;
    } else if (isTrueType(fileInfo) && hasFontSizeAndUnits(size,units)) {
        return true;
    }
    return false;
}
const getGeneratedLanguage = (genType) => isGfxType(genType) ? "cpp" : "c";
const HeaderGenerator = () => {


    let gentype;
    let stm;
    let imageDimensions;
    let fontLineHeight;
    let idnt;
    let fsize;
    let fset;
    let funits;
    let iscale;
    let isArduino;
    let fgcount;


    const fileInfo = useRef("");
    const fileCache = useRef(undefined);
    const [invalidFonIndex,setInvalidFonIndex] = useState(false);
    const [ident, setIdent] = useState("");
    const [fontSet, setFontSet] = useState(0);
    const [fontHeight, setFontHeight] = useState(0);
    const [fontSize, setFontSize] = useState(0);
    const [fontUnits, setFontUnits] = useState("none");
    const [imageScale, setImageScale] = useState("scale_1_1");
    const [imageDim, setImageDim] = useState("");
    const [genType, setGenType] = useState("C");
    const [arduinoGen, setArduino] = useState(false);
    const [exposeStream, setExposeStream] = useState(false);
    const [exposeDecoder, setExposeDecoder] = useState(false);
    const [separateGen, setSeparate] = useState(false);
    const [glyphCount,setGlyphCount] = useState(0);

    const prepareNewFile = (file) => {
        fileCache.current = undefined;
        fileInfo.current = file;
        setIdent(getIdentifier(file));
        // setImageScale(undefined); // set this back so it doesn't accidentally get set to something other than the default
        // setFontSize(undefined);
        // setFontUnits(undefined);
        // setFontSet(undefined);
        return file;
    }

    const handleFileChange = (e) => {
        if(e.target.files.length===0) {
            return;
        }
        const fi = prepareNewFile(e.target.files[0]);
        if (isSupportedImage(fi) ||
            isSupportedFont(fi)
        ) {
            if (fileCache.current) {
                previewFile();
                return;
            }
            let reader = new FileReader();
            reader.onload = async function (evt) {
                fileCache.current = evt.target.result;
                previewFile();
            };
            reader.readAsArrayBuffer(e.target.files[0]);
        }

    };
    const handleIdentChange = (e) => {
        if (ident != e.target.value) {
            idnt = e.target.value;
            setIdent(idnt);
        }
    }
    const handleFontSetValueChange = (e) => {
        let n;
        if(e.target.value.length>0) {
            n = Number.parseInt(e.target.value);
            if (isNaN(n)) {
                n = 0;
            }
        } else {
            n=0;
        }
        fset = n;
        setInvalidFonIndex(false);
        setFontSet(fset);
        previewFile();
    }
    const handleImageScaleChange = (e) => {
        let s = e.target.value;
        if (s === undefined || s === "") {
            s = "scale_1_1";
        }
        iscale = s;
        setImageScale(s);
        previewFile();
    }
    const handleFontSizeValueChange = (e) => {
        let n = Number.parseFloat(e.target.value);
        fsize = n;
        setFontSize(n);
        previewFile();
    }
    const handleFontSizeUnitChange = (e) => {
        funits = e.target.value;
        if(!funits) {
            funits = "none";
        }
        setFontUnits(funits);
        previewFile();
    }
    const handleTypeChange = (e) => {
        gentype = e.target.value;
        setGenType(gentype);
        iscale = "scale_1_1";
        setImageScale(iscale);
        previewFile();
    }
    const handleArduinoChange = (e) => {
        isArduino = e.target.checked;
        console.log(`handle Arduino = ${isArduino}`);
        setArduino(isArduino)
        previewFile();
    }
    
    const handleStreamChange = (e) => {
        stm = e.target.checked;
        setExposeStream(stm);
        previewFile();
    }
    const handleDecoderChange = (e) => {
        setExposeDecoder(e.target.checked);
        previewFile();
    }
    const handleSeparateChange = (e) => {
        setSeparate(e.target.checked);
        previewFile();
    }
    const readImageDimensions = async (data, isSvg = false) => {
        return new Promise((resolve, reject) => {
            if (!isSvg) {
                let dim = tvgDimensions(data);
                if (dim) {
                    resolve(dim);
                }
                else {
                    const imgsrc = URL.createObjectURL(new Blob([data]));
                    const img = new Image();
                    img.onload = () => {
                        dim = {
                            width: img.naturalWidth,
                            height: img.naturalHeight
                        };
                        resolve(dim);
                    };
                    img.src = imgsrc;
                }
            } else {
                let decoder = new TextDecoder('utf-8');
                const svgstr = decoder.decode(data);
                const parser = new DOMParser();
                const doc = parser.parseFromString(svgstr, 'image/svg+xml');
                const svg = doc.documentElement;

                // Get bounding box of all content
                document.body.appendChild(svg);
                let dim;
                let w=svg.getAttributeNS(null,"width");
                let h=svg.getAttributeNS(null,"height");
                if(w && h && w.length>0 && h.length>0) {
                    dim = {
                        width: Math.ceil(parseFloat(w)),
                        height: Math.ceil(parseFloat(h))
                    };
                } else {
                    const bbox = svg.getBBox();
                    dim = {
                        width: Math.ceil(bbox.width + bbox.x),
                        height: Math.ceil(bbox.height + bbox.y)
                    };
                }
                
                document.body.removeChild(svg);
                
                if (dim && dim.width > 0) {
                    resolve(dim);
                } else {
                    reject();
                }
            }
        });
    }
    
    const getCreatedTypeName = () => {
        if (fileInfo.current) {
            if (!genType || genType === "" || genType === "C") {
                if (isText(fileInfo.current)) {
                    return "const char*";
                } else {
                    return "const uint8_t[]";
                }
            }
            if (genType === "GFX3") {
                return gfx3TypeName(fileInfo.current, arduinoGen);
            }
            const fileType = fileInfo.current.type;
            const size = fontSize;
            const units = fontUnits;
            if (fileType === undefined || fileType === "" && hasFileExt(fileInfo.current, ".fon")) {
                return "gfx::win_font";
            } else if (fileType === "image/jpeg") {
                return "gfx::jpg_image";
            } else if (fileType === "image/png") {
                return "gfx::png_image";
            } else if (hasFileExt(fileInfo.current, ".vlw")) {
                return "gfx::vlw_font";
            } else if (isTrueType(fileInfo.current) && hasFontSizeAndUnits(size, units)) {
                return "gfx::tt_font";
            }

            return "gfx::const_buffer_stream";

        }
        return undefined;
    }

    // everything the generated files depend on, apart from the data itself
    const genOptions = {
        identifier: ident,
        fileInfo: fileInfo.current,
        imageDim: imageDim,
        imageScale: imageScale,
        fontSetIndex: fontSet,
        size: fontSize,
        units: fontUnits,
        exposeStream: exposeStream,
        exposeDecoder: exposeDecoder,
        outputType: genType,
        arduino: arduinoGen,
        separate: separateGen
    };
    const generateFiles = async () => {
        if (!fileInfo.current) return undefined;
        return generateHeaderFiles({ ...genOptions, data: await fileInfo.current.arrayBuffer() });
    }
    const revokePicture = () => {
        setTimeout(function () { try { URL.revokeObjectURL(document.getElementById("picture").src); } catch { console.log("couldn't revoke url"); } }, 1000);
    }
    const drawFonString = (cvsctx, fon, str, x, y, col) => {
        let xo = 0;
        let yo = 0;
        for (let i = 0; i < str.length; ++i) {
            if (str.charCodeAt(i) === '\r'.charCodeAt(0)) {
                xo = 0;
            } else if (str.charCodeAt(i) === '\n'.charCodeAt(0)) {
                yo += fon.lineHeight;
                xo = 0;
            } else {
                const ch = str.charCodeAt(i);
                const glyph = fonMakeGlyph(fon, ch, col);
                if (glyph && glyph.width) {
                    const data = new Uint8ClampedArray(glyph.data);
                    const image = new ImageData(data, glyph.width, glyph.height);
                    cvsctx.putImageData(image, xo + x, yo + y);
                    xo += glyph.width;
                } else {
                    xo += fon.width;
                }
            }

        }
    }
    const drawVlwString = (cvsctx, vlw, str, x, y, col) => {
        let xo = 0;
        let yo = 0;
        for (const cp of toUtf32(str)) {
            if (cp === '\r'.charCodeAt(0)) {
                xo = 0;
            } else if (cp === '\n'.charCodeAt(0)) {
                yo += vlw.lineHeight;
                xo = 0;
            } else {
                const glyph = vlwMakeGlyph(vlw, cp, col);
                if (glyph && glyph.width) {
                    const data = new Uint8ClampedArray(glyph.data);
                    const image = new ImageData(data, glyph.width, glyph.height);
                    cvsctx.putImageData(image, xo + x + glyph.offset.x, yo + y + glyph.offset.y);
                    xo += glyph.advWidth;
                } else {
                    xo += vlw.spaceWidth;
                }
            }
        }
    }
    const previewFile = () => {
        if ((!fileInfo.current) || (!fileCache.current)) {
            console.log("No gen info");
            return;
        }
        let fcache = fileCache.current;

        const finfo = fileInfo.current;
        if (!fsize) {
            fsize = fontSize;
        }
        if (!funits) {
            funits = fontUnits;
        }
        if (!iscale) {
            iscale = imageScale;
        }
        if(!fgcount) {
            fgcount = glyphCount;
        }
        if (!fset) {
            fset = fontSet;
        }
        if (!gentype) {
            if (!genType) {
                gentype = "C";
            } else {
                gentype = genType;
            }
        }
        if (isSupportedImage(finfo)) {
            if (hasFileExt(fileInfo.current, ".tvg")) {
                tvgRender("tinyvg", fcache);
                const pic = document.getElementById("tinyvg");
                readImageDimensions(fcache, false).then((value) => {
                    imageDimensions = value;
                    setImageDim(imageDimensions);
                    let w = imageDimensions.width;
                    let h = imageDimensions.height;
                    pic.style = `width: ${w}px; height: ${h}px`;
                });
            } else if (hasFileExt(fileInfo.current, ".svg")) {
                const pic = document.getElementById("svgContainer");
                if (!pic) {
                    console.log("Could not find svg container");
                } else {
                    const decoder = new TextDecoder();
                    const str = decoder.decode(fcache);
                    pic.innerHTML = str;
                    readImageDimensions(fcache, true).then((value) => {
                        imageDimensions = value;
                        setImageDim(imageDimensions);
                        let w = imageDimensions.width;
                        let h = imageDimensions.height;
                        pic.style = `width: ${w}px; height: ${h}px`;
                        pic.lastElementChild.setAttribute("width", w);
                        pic.lastElementChild.setAttribute("height", h);
                    });
                }
            } else {
                const pic = document.getElementById("picture");
                if (!pic) {
                    console.log("Could not find picture");
                } else {
                    const blb = new Blob([fcache]);
                    const url = URL.createObjectURL(blb);
                    pic.src = url;
                    readImageDimensions(fcache, hasFileExt(fileInfo.current, ".svg")).then((value) => {
                        imageDimensions = value;
                        setImageDim(imageDimensions);
                        let w = imageDimensions.width;
                        let h = imageDimensions.height;
                        if (finfo.type === "image/jpeg" && iscale) {
                            if (gentype === "GFX2") {
                                const dim = jpgScaleDim({ width: w, height: h }, iscale);
                                w = dim.width;
                                h = dim.height;
                            }
                        }
                        pic.width = w;
                        pic.height = h;
                    });

                }
            }
        } else if (hasFileExt(fileInfo.current, ".fon")) {

            let fon;
            const cvs = document.getElementById("rasterFont");
            if (!cvs) {
                console.log("Couldn't find font canvas");
                return;
            }
            try {
                // the set index is only for GFX 2.x. The others take the file whole
                fon = fonLoad(fcache, gentype === "GFX2" ? fset : 0);
                setInvalidFonIndex(false);
                fgcount=fonGlyphCount(fon)
                setGlyphCount(fgcount);
            }
            catch {
                console.log("Couldn't load font");
                const ctx = cvs.getContext("2d");
                ctx.clearRect(0, 0, cvs.width, cvs.height);
                setInvalidFonIndex(true);
                return;
            }
            fontLineHeight = fon.lineHeight;
            setFontHeight(fontLineHeight);

            // room for the three lines below
            cvs.width = fontLineHeight * 27;
            cvs.height = fontLineHeight * 4;

            const ctx = cvs.getContext("2d");
            ctx.clearRect(0, 0, cvs.width, cvs.height);

            drawFonString(ctx, fon,
                "0123456789/\\.,_-+()[]{}$%?\nABCDEFGHIJKLMNOPQRSTUVWXYZ\nabcdefghijklmnopqrstuvwxyz", 0, 0, 0x000000FF);

        } else if (hasFileExt(fileInfo.current, ".vlw")) {
            const vlw = vlwLoad(fcache);
            fontLineHeight = vlw.lineHeight;
            setFontHeight(fontLineHeight);
            fgcount=vlwGlyphCount(vlw);
            setGlyphCount(fgcount);
            const cvs = document.getElementById("rasterFont");
            if (!cvs) {
                console.log("Couldn't find font canvas");
            } else {
                // room for the three lines below
                cvs.width = fontLineHeight * 27;
                cvs.height = fontLineHeight * 4;
                const ctx = cvs.getContext("2d");
                ctx.clearRect(0, 0, cvs.width, cvs.height);
                drawVlwString(ctx, vlw,
                    "0123456789/\\.,_-+()[]{}$%?\nABCDEFGHIJKLMNOPQRSTUVWXYZ\nabcdefghijklmnopqrstuvwxyz", 0, 0, 0xFF000000);
            }
        } else if (isTrueType(fileInfo.current)) {
            const spn = document.getElementById("vectorFont");
            if (!spn) {
                console.log("Couldn't find font container");
            } else {
                const blb = new Blob([fcache]);
                if (!idnt) {
                    idnt = ident;
                }
                if (!idnt) {
                    idnt = getIdentifier(fileInfo.current);
                }
                const fnturl = URL.createObjectURL(blb);
                const fnt = new FontFace(idnt, `url(${fnturl})`);
                fnt.load().then(() => {
                    document.fonts.add(fnt);
                    URL.revokeObjectURL(fnturl);
                    let f = fsize;
                    let u = funits;
                    if(gentype !== "GFX2" || !hasFontSizeAndUnits(f,u)) {
                        f = 2;
                        u="em";
                    }
                    spn.innerHTML = `<pre style="font: ${f}${u} ${idnt}; color: #FF0FF0;">` +
                        "0123456789/\\.,_-+()[]{}$%?\nABCDEFGHIJKLMNOPQRSTUVWXYZ\nabcdefghijklmnopqrstuvwxyz".replace(/[\u00A0-\u9999<>\&]/g, i => '&#' + i.charCodeAt(0) + ';') +
                        "</pre>";
                });
            }
        }
    }

    const handleDropFiles = (e) => {
        e.preventDefault();
        const inputFile = document.getElementById("file");
        inputFile.files = e.dataTransfer.files;
        const fi = prepareNewFile(e.dataTransfer.files[0]);
        if (isSupportedImage(fi) ||
            isSupportedFont(fi)
        ) {
            if (fileCache.current) {
                previewFile();
                return;
            }
            let reader = new FileReader();
            reader.onload = async function (evt) {
                fileCache.current = evt.target.result;
                previewFile();
            };
            reader.readAsArrayBuffer(e.dataTransfer.files[0]);
        }
    }
    // in GFX 3 these are an image or a font, over a decoder and a stream
    const isGfx3Object = genType === "GFX3" && !!fileInfo.current && (isSupportedImage(fileInfo.current) || isSupportedFont(fileInfo.current));
    const warnings = genType === "GFX3" && fileInfo.current ? gfx3Warnings(fileInfo.current, fileCache.current) : [];
    const preview = fileInfo.current && isValidIdentifer(ident) ? generateHeaderFiles({ ...genOptions, contents: fileCache.current }) : undefined;
    return (
        <>
            <div id="drop-target" onDrop={handleDropFiles} className="dropTarget" onDragOver={(event) => event.preventDefault()}>
                {!fileInfo.current && (<p>Select or drag a file here</p>)}
                <div>
                    <table className="options">
                        <tbody>
                            <tr>
                                <td colSpan={2}><input id="file" type="file" onChange={handleFileChange} /></td>
                            </tr>
                            {fileInfo.current && (<>
                                <tr>
                                    <td><label htmlFor="output">Output:</label></td>
                                    <td>
                                        <select id="output" defaultValue={genType} onChange={handleTypeChange}>
                                            <option value="C">Raw C/++</option>
                                            <option value="GFX2">GFX 2.x</option>
                                            <option value="GFX3">GFX 3.x</option>
                                        </select>
                                    </td>
                                </tr>
                                <tr>
                                    <td><label htmlFor="arduino">Arduino:</label></td>
                                    <td><input type="checkbox" id="arduino" onChange={handleArduinoChange} /></td>
                                </tr>
                                <tr>
                                    <td><label htmlFor="separate">Separate {sourceExtension(genType, arduinoGen)} file:</label></td>
                                    <td><input type="checkbox" id="separate" checked={separateGen} onChange={handleSeparateChange} /></td>
                                </tr>
                                <tr>
                                    <td><label>Identifier: </label></td><td><input type="text" id="identifier" value={ident} onChange={handleIdentChange} /></td>
                                </tr>
                                {hasFileExt(fileInfo.current, ".fon") && genType === "GFX2" && (
                                    <tr>
                                        <td><label>Set Index: </label></td>
                                        <td>
                                            <input type="text" onChange={handleFontSetValueChange} />
                                        </td>
                                    </tr>
                                )}
                                {isTrueType(fileInfo.current) && genType === "GFX2" && (
                                    <tr>
                                        <td><label>Size: </label></td>
                                        <td>
                                            <input type="text" onChange={handleFontSizeValueChange} />
                                            <select onChange={handleFontSizeUnitChange}>
                                                <option value="none">none</option>
                                                <option value="em">em</option>
                                                <option value="px">px</option>
                                            </select>
                                        </td>
                                    </tr>
                                )}
                                {((genType === "GFX2" && isSpecializedType(fileInfo.current, fontSize, fontUnits)) || isGfx3Object) && (
                                    <tr>
                                        <td><label>Stream: </label></td>
                                        <td>
                                            <input type="checkbox" checked={exposeStream} onChange={handleStreamChange} />
                                        </td>
                                    </tr>
                                )}
                                {isGfx3Object && (
                                    <tr>
                                        <td><label>Decoder: </label></td>
                                        <td>
                                            <input type="checkbox" id="decoder" checked={exposeDecoder} onChange={handleDecoderChange} />
                                        </td>
                                    </tr>
                                )}
                                {fileInfo.current.type == "image/jpeg" && genType === "GFX2" && (
                                    <tr>
                                        <td><label>Scale: </label></td>
                                        <td>
                                            <select onChange={handleImageScaleChange}>
                                                <option value="scale_1_1">1:1</option>
                                                <option value="scale_1_2">1:2</option>
                                                <option value="scale_1_4">1:4</option>
                                                <option value="scale_1_8">1:8</option>
                                            </select>
                                        </td>
                                    </tr>
                                )}
                            </>)}
                        </tbody>
                    </table>
                </div>
                {fileInfo.current && (
                    <section className="details">
                        <h3>File details</h3>
                        <ul>
                            {fileInfo.current.type && (
                                <li>MIME: <span>{fileInfo.current.type}</span></li>)}
                            {isSupportedImage(fileInfo.current) && imageDim && (
                                <li>Dimensions: <span>{imageDim.width}x{imageDim.height}</span></li>)}
                            {isRasterFont(fileInfo.current) && (fontHeight > 0) && (
                                <li>Line Height: <span>{fontHeight}</span></li>)}
                            {isRasterFont(fileInfo.current) && (
                                <li>Glyph Count: <span>{glyphCount}</span></li>)}
                            <li>Size: <span>{fileInfo.current.size} bytes</span></li>
                            <li>Type: <span>{getCreatedTypeName()}</span></li>

                        </ul>
                    </section>
                )}
                {fileInfo.current && (<>
                    {isValidIdentifer(ident) && (!hasFileExt(fileInfo.current, ".fon") || invalidFonIndex===false) && (
                        <FileButtons separate={separateGen} sourceExtension={sourceExtension(genType, arduinoGen)} generate={generateFiles} />)
                    }
                    {!isValidIdentifer(ident) && (
                        <>
                            <span className="error">Error: Invalid identifier</span>
                        </>
                    )}
                    {(hasFileExt(fileInfo.current, ".fon") && invalidFonIndex) && (
                        <>
                            <span className="error">Error: Invalid font index</span>
                        </>
                    )}</>
                )
                }
            </div>
            {warnings.map((w, i) => (<p key={i} className="warnings">Warning: {w}</p>))}
            {fileInfo.current && (<>
                {hasFileExt(fileInfo.current, ".tvg") && (<div className="picture"><svg id="tinyvg" xmlns="http://www.w3.org/2000/svg"></svg></div>)}
                {!hasFileExt(fileInfo.current, ".tvg") && !hasFileExt(fileInfo.current, ".svg") && isSupportedImage(fileInfo.current) && (<div className="picture"><img id="picture" alt={fileInfo.current.name} onLoad={revokePicture()} /></div>)}
                {hasFileExt(fileInfo.current, ".svg") && isSupportedImage(fileInfo.current) && (<div id="svgContainer" className="picture" />)}
                {(hasFileExt(fileInfo.current, ".fon") || hasFileExt(fileInfo.current, ".vlw")) && (<div className="picture"><canvas id="rasterFont" width={800} height={300} /></div>)}
                {isTrueType(fileInfo.current) && (<div className="picture"><span id="vectorFont" /></div>)}
                {preview && (<GeneratedCode language={getGeneratedLanguage(genType)} {...preview} />)}
            </>)}
        </>
    );
};

export default HeaderGenerator;
