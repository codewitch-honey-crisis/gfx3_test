// Generates the header generator's output: a file embedded in C, C++, or C++ for GFX.
// There's no user interface in here (see HeaderGenerator.jsx)
import {
    assembleFiles, generateByteArrayLiteral, generateGfx3Data, generateStringLiteral, gfx3StreamArguments, gfx3StreamType, isGfxType
} from './CGen';

export const isText = (fileInfo) => {
    return (fileInfo.type.endsWith("/json") || fileInfo.type.endsWith("/xml") || fileInfo.type.endsWith("+xml") || fileInfo.type.startsWith("text/"));
}
export const hasFileExt = (fileInfo, cmp) => {
    return fileInfo && (fileInfo.name && fileInfo.name.toLowerCase().endsWith(cmp.toLowerCase()));
}
export const isTrueType = (fileInfo) => {
    const n = fileInfo.name.toLowerCase();
    return n.endsWith(".ttf") || n.endsWith(".otf");
}
export const jpgScaleDim = (dim, scale) => {
    let factor = 1;
    switch (scale) {
        case "scale_1_2":
            factor = .5; break;
        case "scale_1_4":
            factor = .25; break;
        case "scale_1_8":
            factor = .125; break;
        default: // case "scale_1_1": 
            return dim;
    }
    return { width: Math.ceil(dim.width * factor), height: Math.ceil(dim.height * factor) };
}
// what a file is: "fon", "vlw", "ttf", "jpg", "png", "svg", "tvg", or undefined for anything else
const fileKind = (fileInfo) => {
    if (hasFileExt(fileInfo, ".fon")) return "fon";
    if (fileInfo.type === "image/jpeg") return "jpg";
    if (fileInfo.type === "image/svg+xml") return "svg";
    if (hasFileExt(fileInfo, ".tvg")) return "tvg";
    if (fileInfo.type === "image/png") return "png";
    if (hasFileExt(fileInfo, ".vlw")) return "vlw";
    if (isTrueType(fileInfo)) return "ttf";
    return undefined;
}
const describeKind = (kind, fileInfo, isGfx) => {
    switch (kind) {
        case "fon": return "Windows 3.1 raster font";
        case "vlw": return "Processing antialiased raster font";
        case "ttf": return hasFileExt(fileInfo, ".otf") ? "OpenType vector font" : "TrueType vector font";
        case "jpg": return "JPEG image";
        case "png": return "PNG image";
        case "svg": return "Scalable Vector Graphic";
        case "tvg": return "TinyVG binary vector graphic";
    }
    return isGfx ? "constant data stream" : "constant source data";
}

// ---------------------------------------------------------------------------------------------
// GFX 3
// ---------------------------------------------------------------------------------------------
// what each kind of file is in GFX 3
const GFX3_KINDS = {
    png: { include: "gfx_png_image.hpp", decoder: "png_image_decoder", type: "raster_image", image: true },
    jpg: { include: "gfx_jpg_image.hpp", decoder: "jpg_image_decoder", type: "raster_image", image: true },
    svg: { include: "gfx_svg_image.hpp", decoder: "svg_image_decoder", type: "vector_image", image: true },
    tvg: { include: "gfx_tvg_image.hpp", decoder: "tvg_image_decoder", type: "vector_image", image: true },
    // (the argument between the stream and the allocator)
    fon: { include: "gfx_win_font.hpp", decoder: "win_font_decoder", type: "raster_font", extra: "nullptr, " },
    vlw: { include: "gfx_vlw_font.hpp", decoder: "vlw_font_decoder", type: "raster_font", extra: "" },
    ttf: { include: "gfx_ttf_font.hpp", decoder: "ttf_font_decoder", type: "vector_font", extra: "0, " },
};
export const gfx3TypeName = (fileInfo, arduino) => {
    const kind = GFX3_KINDS[fileKind(fileInfo)];
    return kind ? `gfx::${kind.type}` : gfx3StreamType(arduino);
}

const UNITS_PER_INCH = { pt: 72, pc: 6, mm: 25.4, cm: 2.54, in: 1 };
const svgLength = (text) => {
    const m = /^\s*([+-]?(?:\d+\.?\d*|\.\d+)(?:[eE][+-]?\d+)?)\s*(px|pt|pc|mm|cm|in|em|ex)?\s*$/i.exec(text ?? "");
    if (!m) return 0; // (a percentage is of whatever it's put in, so it isn't a size)
    const v = Number(m[1]), unit = (m[2] ?? "px").toLowerCase();
    if (!(v > 0)) return 0;
    if (unit === "px") return v;
    if (unit === "em") return v * 16;
    if (unit === "ex") return v * 8;
    return v / UNITS_PER_INCH[unit] * 96;
}
// The size svg_image_decoder gives for a file. A browser's idea of it can be different
export const gfx3SvgDimensions = (text) => {
    const root = new DOMParser().parseFromString(text, "image/svg+xml").documentElement;
    if (!root || root.localName !== "svg") return undefined;
    let w = svgLength(root.getAttribute("width")), h = svgLength(root.getAttribute("height"));
    const box = (root.getAttribute("viewBox") ?? "").trim().split(/[\s,]+/).map(Number);
    if (box.length === 4 && box[2] > 0 && box[3] > 0) {
        if (w === 0 && h === 0) { w = box[2]; h = box[3]; }
        if (w === 0) w = h * box[2] / box[3];
        if (h === 0) h = w * box[3] / box[2];
    } else {
        if (w === 0) w = 300;
        if (h === 0) h = 150;
    }
    while (w > 32767 || h > 32767) { w /= 2; h /= 2; }
    const whole = (v) => Math.max(1, Math.ceil(v - 1 / 256));
    return { width: whole(w), height: whole(h) };
}
// Reads a JPEG's frame header: { width, height, supported }. The size is the one in the
// file: a browser swaps it for a photo that its EXIF data says is on its side
export const jpgInfo = (data) => {
    const view = new DataView(data);
    let i = 2;
    while (i + 9 < view.byteLength) {
        if (view.getUint8(i) !== 0xFF) return undefined;
        const marker = view.getUint8(i + 1);
        if (marker === 0xFF) { ++i; continue; }
        if (marker >= 0xC0 && marker <= 0xCF && marker !== 0xC4 && marker !== 0xC8 && marker !== 0xCC) {
            const components = view.getUint8(i + 9);
            return {
                width: view.getUint16(i + 7), height: view.getUint16(i + 5),
                supported: marker <= 0xC1 && view.getUint8(i + 4) === 8 && (components === 1 || components === 3)
            };
        }
        i += 2 + view.getUint16(i + 2);
    }
    return undefined;
}
// The decoder calls that turn on reading of what's embedded in an SVG. They're only made
// for files that have something, because each of them links more code
const svgEmbeds = (text) => {
    const calls = [];
    const faces = text.match(/@font-face\s*\{[^}]*\}/g) ?? [];
    let outlines = false, pictures = false;
    for (const face of faces) {
        for (const m of face.matchAll(/base64\s*,\s*([A-Za-z0-9+/]{6})/g)) {
            // by what the font starts with: 00 01 00 00, OTTO, true or ttcf
            if (/^(AAEAA|T1RUT|dHJ1Z|dHRjZ)/.test(m[1])) outlines = true;
            else if (!/^d09G/.test(m[1])) pictures = true; // (WOFF is read by neither)
        }
    }
    if (outlines) calls.push("enable_embedded_fonts");
    if (pictures) calls.push("enable_embedded_raster_fonts");
    if (/<image\b[^>]*href\s*=\s*["']\s*data:image\//.test(text)) calls.push("enable_embedded_images");
    return calls;
}
/** Things to tell the user about a file in GFX 3. contents is an ArrayBuffer. */
export const gfx3Warnings = (fileInfo, contents) => {
    const kind = fileKind(fileInfo);
    const warnings = [];
    if (!contents) return warnings;
    if (kind === "jpg") {
        const info = jpgInfo(contents);
        if (info && !info.supported) warnings.push("GFX 3 can't read this JPEG: it only takes baseline files, in gray or color. Save it again without \"progressive\".");
    } else if (kind === "svg") {
        const text = new TextDecoder().decode(contents);
        if (/<(\w+:)?text\b/.test(text) && svgEmbeds(text).every((c) => c === "enable_embedded_images")) {
            warnings.push("This SVG has text, but no font that GFX 3 can read. To draw the text, check \"Decoder\" and give the decoder a fallback_font().");
        }
    }
    return warnings;
}

const generateGfx3 = (options) => {
    const { identifier, fileInfo, imageDim, exposeStream, exposeDecoder, arduino, contents, data } = options;
    const kindName = fileKind(fileInfo);
    const kind = GFX3_KINDS[kindName];
    const istext = isText(fileInfo);
    const description = describeKind(kindName, fileInfo, true);
    const streamType = gfx3StreamType(arduino);
    let decl = "";
    let impl = generateGfx3Data(`${identifier}_data`, data, istext, arduino) + "\r\n\r\n";
    const streamArguments = gfx3StreamArguments(`${identifier}_data`, istext, arduino);
    if (!kind) {
        decl += "#include <stdint.h>\r\n#include \"gfx_core.hpp\"\r\n\r\n";
        decl += `/// @brief A ${description}\r\n`;
        decl += `extern ${streamType} ${identifier};\r\n`;
        impl += `${streamType} ${identifier}\r\n    (${streamArguments});\r\n`;
        return { declarations: decl, implementation: impl, usage: `// use ${identifier}\r\n` };
    }
    let dim = imageDim && imageDim.width > 0 && imageDim.height > 0 ? imageDim : undefined;
    let embeds = [];
    if (contents && kindName === "svg") {
        const text = new TextDecoder().decode(contents);
        dim = gfx3SvgDimensions(text) ?? dim;
        embeds = svgEmbeds(text);
    } else if (contents && kindName === "jpg") {
        dim = jpgInfo(contents) ?? dim;
    }
    decl += "#include <stdint.h>\r\n#include \"gfx_core.hpp\"\r\n#include \"gfx_positioning.hpp\"\r\n";
    decl += `#include "${kind.include}"\r\n\r\n`;
    if (kind.image && dim) {
        decl += `/// @brief The size of ${identifier} in pixels\r\n`;
        decl += `constexpr gfx::size16 ${identifier}_dimensions(${dim.width}, ${dim.height});\r\n`;
    }
    decl += `/// @brief A ${description}. Call ${identifier}_initialize() before you use it\r\n`;
    decl += `extern gfx::${kind.type} ${identifier};\r\n`;
    decl += `/// @brief Gets ${identifier} ready to use\r\n`;
    decl += `/// @param alloc where it takes memory from, now and when it's drawn. It must outlive ${identifier}\r\n`;
    decl += "/// @return gfx::gfx_result::success, or what went wrong\r\n";
    decl += `gfx::gfx_result ${identifier}_initialize(gfx::allocator& alloc = gfx::default_allocator());\r\n`;
    if (exposeDecoder) {
        decl += `/// @brief What reads the file, for its settings\r\n`;
        decl += `extern gfx::${kind.decoder} ${identifier}_decoder;\r\n`;
    }
    if (exposeStream) {
        decl += `/// @brief A ${description} constant source stream\r\n`;
        decl += `extern ${streamType} ${identifier}_stream;\r\n`;
    }
    impl += `${exposeStream ? "" : "static "}${streamType} ${identifier}_stream\r\n    (${streamArguments});\r\n`;
    // An image and its decoder are given their allocator when they're constructed, which is
    // before main(). They get this copy, so that it can be set later
    impl += `static gfx::allocator ${identifier}_allocator = gfx::default_allocator();\r\n`;
    impl += `${exposeDecoder ? "" : "static "}gfx::${kind.decoder} ${identifier}_decoder\r\n    (${identifier}_stream, ${kind.extra ?? ""}${identifier}_allocator);\r\n`;
    impl += `gfx::${kind.type} ${identifier}\r\n    (${identifier}_decoder${kind.image ? `, ${identifier}_allocator` : ""});\r\n`;
    impl += `gfx::gfx_result ${identifier}_initialize(gfx::allocator& alloc) {\r\n`;
    impl += "    // give back what an earlier call took, to where it came from\r\n";
    impl += `    ${identifier}_decoder.deinitialize();\r\n`;
    impl += `    ${identifier}_allocator = alloc;\r\n`;
    for (const call of embeds) impl += `    ${identifier}_decoder.${call}();\r\n`;
    impl += `    return ${identifier}_decoder.initialize();\r\n`;
    impl += "}\r\n";
    let usage = `if (${identifier}_initialize() == gfx::gfx_result::success) {\r\n`;
    if (kind.image) {
        usage += `    gfx::draw::fast_image(destination, gfx::spoint16(0, 0), ${identifier});\r\n`;
    } else {
        // a raster font looks best at the sizes in the file
        const size = kindName === "ttf" ? "24" : `${identifier}.size_at(0)`;
        usage += `    gfx::draw::fast_text(destination, gfx::srect16(destination.bounds()),\r\n`;
        usage += `        gfx::text_info("Hello", ${identifier}, ${size}), color);\r\n`;
    }
    usage += "}\r\n";
    return { declarations: decl, implementation: impl, usage };
}

// ---------------------------------------------------------------------------------------------
// Raw C/C++ and GFX 2.x
// ---------------------------------------------------------------------------------------------
const generateRawOrGfx2 = (options) => {
    const { identifier, fileInfo, imageDim, fontSetIndex, size, units, exposeStream, outputType, arduino, data } = options;
    const imageScale = options.imageScale ? options.imageScale : "scale_1_1";
    const isGfx = isGfxType(outputType);
    const istext = isText(fileInfo);
    const kind = fileKind(fileInfo);
    const isTtf = kind === "ttf" && size && !isNaN(size) && size != 0 && units && units !== "" && units !== "none";
    const isSpecialized = kind === "fon" || kind === "vlw" || kind === "jpg" || kind === "png" || isTtf;
    const isVector = kind === "svg" || kind === "tvg";
    const isImage = isVector || kind === "jpg" || kind === "png";
    const commentPart = describeKind(kind, fileInfo, isGfx);
    const imgSize = imageDim && imageDim.width > 0 && imageDim.height > 0 ? imageDim : undefined;
    const dimensions = (dim) => `#define ${identifier.toUpperCase()}_DIMENSIONS {${dim.width}, ${dim.height}}\r\n\r\n`;
    const length = data ? data.byteLength : fileInfo.size;

    let decl = "";
    if (arduino) {
        decl += "#include <Arduino.h>\r\n";
    }
    if (isGfx || !istext) {
        decl += "#include <stdint.h>\r\n";
    }
    if (isGfx) {
        if (isSpecialized) {
            const [include, type] = {
                fon: ["gfx_win_font.hpp", "win_font"], vlw: ["gfx_vlw_font.hpp", "vlw_font"], jpg: ["gfx_jpg_image.hpp", "jpg_image"],
                png: ["gfx_png_image.hpp", "png_image"], ttf: ["gfx_tt_font.hpp", "tt_font"]
            }[kind];
            decl += `#include "${include}"\r\n\r\n`;
            if (imgSize && isImage) {
                decl += dimensions(kind === "jpg" ? jpgScaleDim(imgSize, imageScale) : imgSize);
            }
            decl += `/// @brief A ${commentPart}\r\n`;
            decl += `extern gfx::${type} ${identifier};\r\n`;
        } else {
            decl += "#include \"gfx_core.hpp\"\r\n";
            if (isVector && imgSize) {
                decl += "#include \"gfx_positioning.hpp\"\r\n\r\n";
                decl += `const constexpr gfx::sizef ${identifier}_dimensions(${imgSize.width}, ${imgSize.height});\r\n`;
            }
            decl += `\r\n/// @brief A ${commentPart}\r\n`;
            decl += `extern gfx::const_buffer_stream ${identifier};\r\n`;
        }
        if (exposeStream && isSpecialized) {
            decl += `/// @brief A ${commentPart} constant source stream\r\n`;
            decl += `extern gfx::const_buffer_stream ${identifier}_stream;\r\n`;
        }
    } else {
        if (istext) {
            decl += `#define ${identifier.toUpperCase()}_LENGTH (${length})\r\n`;
        }
        if (isImage && imgSize) {
            decl += dimensions(imgSize);
        }
        decl += "#ifdef __cplusplus\r\nextern \"C\"\r\n#else\r\nextern\r\n#endif\r\n";
        decl += `/// @brief A ${commentPart}\r\n`;
        decl += istext ? `const char* ${identifier};\r\n` : `const uint8_t ${identifier}[];\r\n`;
    }

    let impl = "";
    if (isGfx) {
        const literal = istext ? generateStringLiteral : generateByteArrayLiteral;
        impl += literal(identifier + "_data", data, true, arduino) + "\r\n\r\n";
        if (isSpecialized) {
            impl += `${exposeStream ? "" : "static "}gfx::const_buffer_stream ${identifier}_stream\r\n    (${identifier}_data, sizeof(${identifier}_data));\r\n`;
        }
        if (kind === "fon") {
            impl += `gfx::win_font ${identifier}\r\n    (${identifier}_stream${fontSetIndex ? `, ${fontSetIndex}` : ""});\r\n`;
        } else if (kind === "vlw") {
            impl += `gfx::vlw_font ${identifier}\r\n    (${identifier}_stream);\r\n`;
        } else if (kind === "jpg") {
            impl += `gfx::jpg_image ${identifier}\r\n    (${identifier}_stream${imageScale !== "scale_1_1" ? `, gfx::jpg_scale::${imageScale}` : ""});\r\n`;
        } else if (kind === "png") {
            impl += `gfx::png_image ${identifier}\r\n    (${identifier}_stream);\r\n`;
        } else if (isTtf) {
            impl += `gfx::tt_font ${identifier}\r\n    (${identifier}_stream, ${size}, gfx::font_size_units::${units});\r\n`;
        } else if (istext) {
            impl += `gfx::const_buffer_stream ${identifier}\r\n    ((const uint8_t*)${identifier}_data, ${length});\r\n`;
        } else {
            impl += `gfx::const_buffer_stream ${identifier}\r\n    (${identifier}_data, sizeof(${identifier}_data));\r\n`;
        }
    } else {
        const literal = istext ? generateStringLiteral : generateByteArrayLiteral;
        impl += literal(identifier, data, false, arduino) + "\r\n";
    }
    return { declarations: decl, implementation: impl, usage: `// use ${identifier}\r\n` };
}

/**
 * Generates the files. options:
 *   identifier, fileInfo ({ name, type, size }), imageDim, arduino
 *   outputType: "C", "GFX2" or "GFX3"
 *   separate: put the definitions in a .c or .cpp
 *   exposeStream (GFX), exposeDecoder (GFX 3)
 *   imageScale, fontSetIndex, size, units (GFX 2.x)
 *   data: the file as an ArrayBuffer, or undefined to leave it out, for a preview
 *   contents: the same, but only looked at, so a preview says what the real thing will
 * returns { header, source, headerName, sourceName }
 */
export const generateHeaderFiles = (options) => {
    const parts = options.outputType === "GFX3" ? generateGfx3({ ...options, contents: options.contents ?? options.data }) : generateRawOrGfx2(options);
    return assembleFiles({ ...options, page: "header", ...parts });
}
