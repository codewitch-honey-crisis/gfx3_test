// just some utility functions for rendering C/++ code
const toHex = (code) => {
    let result = code.toString(16);
    if (result.length === 1) {
        return "0" + result;
    }
    return result;
}
export const generateText = (data, startSpacing = 0) => {
    let result = "\"";
    if(data) {
        const view = new DataView(data);
        let j = startSpacing;
        for (let i = 0; i < view.byteLength; i++) {
            if (i > 0 && 0 === (j % 80) && i < view.byteLength - 1) {
                result += "\"\r\n    \"";
            }
            let charcode = view.getUint8(i);
            if (charcode < 0x80) {
                const ch = String.fromCharCode(charcode);
                switch (ch) {
                    case '\r':
                        result += "\\r";
                        break;
                    case '\n':
                        result += "\\n";
                        if (i < view.byteLength - 1) {
                            result += "\"\r\n    \"";
                        }
                        j = 0;
                        break;
                    case '\t':
                        result += "\\t";
                        break;
                    case '"':
                        result += "\\\"";
                        break;
                    case '\\':
                        result += "\\\\";
                        break;
                    default:
                        result += ch;
                        break;
                }
            }
            else {
                result += `\\x${toHex(charcode)}`;
                // a hex escape takes every hex digit after it, so one that's part of
                // the text has to go in a literal of its own
                if (i < view.byteLength - 1 && /[0-9A-Fa-f]/.test(String.fromCharCode(view.getUint8(i + 1)))) {
                    result += "\"\"";
                }
            }
            ++j;
        }
    } else {
        result += "...";
    }
    return result + "\"";
}
export const generateBinary = (data, width) => {
    let result = "";
    if(data) {
        if(!width || width===0) {
            width = 30;
        }
        const view = new DataView(data);
        for (let i = 0; i < view.byteLength; ++i) {
            if (0 === (i % (width))) {
                if (i < view.byteLength - 1) {
                    result += "\r\n    ";
                } else {
                    result += "\r\n";
                }
            }
            let append = ("0x" + toHex(view.getUint8(i)));
            if (i < view.byteLength - 1) {
                append += ", ";
            }
            result += append;
        }
    } else {
        result = "...";
    }
    return result;
}

export const generateStringLiteral = (name, data, isStatic, isArduino) => {
    let result = "";
    if (isStatic) {
        result = `static const char* ${name}`
        if(isArduino) {
            result += " PROGMEM";
        }
        result+= ` = ${generateText(data, 18 + name.length)};`;
        return result;
    }
    result = `const char* ${name}`
    if(isArduino) {
        result += " PROGMEM";
    }
    result+= ` = ${generateText(data, 18 + name.length)};`;
    return result;
}

export const generateByteArrayLiteral = (name, data, isStatic, isArduino, width) => {
    let result = "";
    if (isStatic) {
        result = `static const uint8_t ${name}[]`;
        if(isArduino) {
            result+= " PROGMEM";
        }
        result+=` = {${generateBinary(data,width)}};`;
        return result;
    }
    result = `const uint8_t ${name}[]`;
    if(isArduino) {
        result+= " PROGMEM";
    }
    result += ` = {${generateBinary(data,width)}};`;
    return result;
}
// The extension of a generated header, and of the source file that can go with it.
// Raw output is C unless it's for Arduino, whose macros are C++
export const isGfxType = (outputType) => !!outputType && outputType !== "C";
export const headerExtension = (outputType) => isGfxType(outputType) ? ".hpp" : ".h";
export const sourceExtension = (outputType, isArduino) => (isGfxType(outputType) || isArduino) ? ".cpp" : ".c";

// Puts a generated file together from its two halves: the declarations, and the
// definitions that belong in just one translation unit.
//
// Without a separate source, both go in the header, and the definitions wait for
// somebody to #define <IDENT>_IMPLEMENTATION. With one, they go in a .c or .cpp of
// their own, and there's nothing to define.
// options: { identifier, page, outputType, arduino, separate, usage, declarations, implementation }
// returns { header, source, headerName, sourceName }, where source is undefined unless separate is set
export const assembleFiles = (options) => {
    const { identifier, page, outputType, arduino, separate, usage, declarations, implementation } = options;
    const isGfx = isGfxType(outputType);
    const headerName = `${identifier}${headerExtension(outputType)}`;
    const sourceName = `${identifier}${sourceExtension(outputType, arduino)}`;
    const guard = identifier.toUpperCase() + (isGfx ? "_HPP" : "_H");
    const impl = identifier.toUpperCase() + "_IMPLEMENTATION";
    const generated = `// Automatically generated by https://codewitch-honey-crisis.github.io/gfx_web/${page}\r\n`;
    let header = generated;
    if (separate) {
        header += `// ${sourceName} goes with this header: add it to your project\r\n`;
        header += "\r\n// USAGE:\r\n";
        header += "#if 0\r\n";
        if (outputType === "GFX3") header += "#include <gfx.hpp>\r\n";
        header += `#include "${headerName}"\r\n`;
    } else {
        header += `// #define ${impl} in exactly one\r\n`;
        header += `// translation unit (${isGfx || arduino ? ".cpp" : ".c/.cpp"} file) before including this header\r\n`;
        header += "\r\n// USAGE:\r\n";
        header += "#if 0\r\n";
        if (outputType === "GFX3") header += "#include <gfx.hpp>\r\n";
        header += `#define ${impl}\r\n`;
        header += `#include "${headerName}"\r\n`;
        header += `#undef ${impl}\r\n`;
    }
    header += usage ?? "";
    header += "#endif\r\n";
    header += `#ifndef ${guard}\r\n`;
    header += `#define ${guard}\r\n`;
    header += declarations;
    header += `#endif // ${guard}\r\n`;
    if (separate) {
        return { header, source: `${generated}#include "${headerName}"\r\n\r\n${implementation}`, headerName, sourceName };
    }
    header += `\r\n#ifdef ${impl}\r\n${implementation}#endif // ${impl}\r\n`;
    return { header, source: undefined, headerName, sourceName };
}

// Data for GFX 3. For Arduino it's marked GFX_PROGMEM, which is PROGMEM on the chips
// that need it and nothing on the rest
export const generateGfx3Data = (name, data, isText, isArduino, width) => {
    const attribute = isArduino ? " GFX_PROGMEM" : "";
    if (isText) {
        return `static const char ${name}[]${attribute} = ${generateText(data, 24 + name.length)};`;
    }
    return `static const uint8_t ${name}[]${attribute} = {${generateBinary(data, width)}};`;
}
// the stream type for that data, and what it's constructed with
export const gfx3StreamType = (isArduino) => isArduino ? "gfx::progmem_stream" : "gfx::const_buffer_stream";
export const gfx3StreamArguments = (name, isText, isArduino) => {
    // (a string's terminator isn't part of the file)
    const size = `sizeof(${name})${isText ? " - 1" : ""}`;
    if (isArduino) return `GFX_PROGMEM_ADDRESS(${name}), ${size}`;
    return `${isText ? `(const uint8_t*)${name}` : name}, ${size}`;
}
export const toIdentifier = (name) => {
    let result = "";
    if (name.length === 0) {
        return "_";
    }
    if (name[0] >= '0' && name[0] <= '9') {
        result = "_";
    }
    for (let i = 0; i < name.length; ++i) {
        if ((name[i] >= '0' && name[i] <= '9') || (name[i] >= 'A' && name[i] <= 'Z') || (name[i] >= 'a' && name[i] <= 'z')) {
            result += name[i];
        } else {
            result += "_";
        }
    }
    return result;
}
