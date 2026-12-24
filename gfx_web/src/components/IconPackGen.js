// Generates the icon pack generator's output, in C, C++, or C++ for GFX.
// There's no user interface in here (see IconPackGenerator.jsx)
import {
    assembleFiles, generateByteArrayLiteral, generateGfx3Data, generateStringLiteral, gfx3StreamArguments, gfx3StreamType, isGfxType, toIdentifier
} from './CGen';
import { rasterizeSvg, scaleIcon } from './Icons';

const makeSafeName = (names, name) => {
    let j = 1;
    let cmp = name;
    while (names.has(cmp)) {
        cmp = `${name}${++j}`;
    }
    names.set(cmp, cmp);
    return cmp;
}

/**
 * Generates the files. options:
 *   icons, selected (indices into icons), fileName, arduino
 *   bitDepth: 1, 2, 4 or 8, or 0 for vector icons
 *   clampHeight or clampWidth
 *   outputType: "C", "GFX2" or "GFX3"
 *   separate: put the definitions in a .c or .cpp
 *   preview: leave out the data
 * returns a promise of { header, source, headerName, sourceName }
 */
export const generateIconPackFiles = async (options) => {
    const { icons, selected, fileName, bitDepth, clampWidth, outputType, arduino, preview } = options;
    let { clampHeight } = options;
    if (!(clampHeight > 0) && !(clampWidth > 0)) {
        clampHeight = 32;
    }
    const isGfx = isGfxType(outputType);
    const isGfx3 = outputType === "GFX3";
    const isVector = !(bitDepth > 0);
    const ident = toIdentifier(fileName);
    const upper = ident.toUpperCase();
    const names = new Map();
    if (isGfx3) {
        // (what the pack itself declares)
        for (const taken of ["bit_depth", "height", "width", "initialize"]) names.set(`${ident}_${taken}`, true);
    }
    const items = selected.map((index) => {
        const icon = icons[index];
        return { icon, dim: scaleIcon(icon, clampWidth, clampHeight), id: makeSafeName(names, toIdentifier(`${fileName}_${icon.name}`)) };
    });

    let decl = "";
    if (arduino && !isGfx3) { // (GFX 3 finds PROGMEM for itself)
        decl += "#include <Arduino.h>\r\n";
    }
    decl += "#include <stdint.h>\r\n";
    if (isGfx) {
        decl += "#include <stddef.h>\r\n";
        if (!isVector) {
            decl += "#include \"gfx_pixel.hpp\"\r\n#include \"gfx_bitmap.hpp\"\r\n";
        } else {
            decl += "#include \"gfx_core.hpp\"\r\n#include \"gfx_positioning.hpp\"\r\n";
            if (isGfx3) decl += "#include \"gfx_svg_image.hpp\"\r\n";
        }
    }
    decl += "\r\n";
    const constant = (type, name, value) => isGfx ? `static const ${type} ${ident}_${name} = ${value};\r\n` : `#define ${upper}_${name.toUpperCase()} ${value}\r\n`;
    if (!isVector) {
        decl += constant("size_t", "bit_depth", bitDepth);
    }
    decl += clampHeight > 0 ? constant("uint16_t", "height", clampHeight) : constant("uint16_t", "width", clampWidth);
    decl += "\r\n";
    // (an alpha map in flash that needs reading specially is a type of its own in GFX 3)
    const bitmapType = `gfx::${isGfx3 && arduino ? "progmem_bitmap" : "const_bitmap"}<gfx::alpha_pixel<${bitDepth}>>`;
    if (isGfx3 && isVector) {
        decl += `/// @brief Gets the icons in this file ready to draw. Call it before you use them\r\n`;
        decl += "/// @param alloc where they take memory from, now and when they're drawn. It must outlive them\r\n";
        decl += "/// @return gfx::gfx_result::success, or what went wrong\r\n";
        decl += `gfx::gfx_result ${ident}_initialize(gfx::allocator& alloc = gfx::default_allocator());\r\n`;
    }
    for (const { icon, dim, id } of items) {
        if (!isGfx) {
            const ID = id.toUpperCase();
            if (isVector) {
                decl += `#define ${ID}_DIMENSIONS {${icon.width}, ${icon.height}}\r\n`;
                decl += `#define ${ID}_SCALED_DIMENSIONS {${dim.width}, ${dim.height}}\r\n`;
                decl += `#define ${ID}_SCALE (${dim.scale})\r\n`;
            } else {
                decl += `#define ${ID}_DIMENSIONS {${dim.width}, ${dim.height}}\r\n`;
            }
            decl += "#ifdef __cplusplus\r\nextern \"C\"\r\n#else\r\nextern\r\n#endif\r\n";
        } else if (isVector) {
            decl += `/// @brief "${icon.label}" dimensions\r\n`;
            decl += isGfx3 ? `constexpr gfx::size16 ${id}_dimensions(${icon.width}, ${icon.height});\r\n`
                : `static const gfx::sizef ${id}_dimensions(${icon.width},${icon.height});\r\n`;
            decl += `/// @brief "${icon.label}" scaled dimensions\r\n`;
            decl += isGfx3 ? `constexpr gfx::size16 ${id}_scaled_dimensions(${dim.width}, ${dim.height});\r\n`
                : `static const gfx::size16 ${id}_scaled_dimensions(${dim.width},${dim.height});\r\n`;
            decl += `/// @brief "${icon.label}" target scale\r\n`;
            decl += `static const float ${id}_scale = ${dim.scale};\r\n`;
        }
        if (isVector) {
            decl += `/// @brief "${icon.label}" - a SVG vector icon\r\n`;
            if (isGfx3) {
                decl += `extern gfx::vector_image ${id};\r\n`;
            } else if (isGfx) {
                decl += `extern gfx::const_buffer_stream ${id};\r\n`;
            } else {
                decl += `const char* ${id}${arduino ? " PROGMEM" : ""};\r\n`;
            }
        } else {
            decl += `/// @brief "${icon.label}" - a ${dim.width}x${dim.height} alpha transparency map\r\n`;
            if (isGfx) {
                decl += `extern const ${bitmapType} ${id};\r\n`;
            } else {
                decl += `const uint8_t ${id}[]${arduino ? " PROGMEM" : ""};\r\n`;
            }
        }
    }

    const definitions = [];
    for (const { icon, dim, id } of items) {
        const data_id = isGfx ? `${id}_data` : id;
        let text = "";
        if (!isVector) {
            const data = preview ? undefined : (await rasterizeSvg(icon.svg, icon.width, icon.height, dim.width, dim.height, bitDepth)).bitmap;
            const widthBytes = Math.ceil(dim.width * bitDepth / 8);
            if (isGfx3) {
                text += generateGfx3Data(data_id, data, false, arduino, widthBytes) + "\r\n";
                text += `const ${bitmapType} ${id}\r\n    ({${dim.width}, ${dim.height}}, ${arduino ? `GFX_PROGMEM_ADDRESS(${data_id})` : data_id});\r\n`;
            } else {
                text += generateByteArrayLiteral(data_id, data, isGfx, arduino, widthBytes) + "\r\n";
                if (isGfx) {
                    text += `const ${bitmapType} ${id}\r\n    ({${dim.width}, ${dim.height}}, ${data_id});\r\n`;
                }
            }
        } else {
            const bytes = new TextEncoder().encode(icon.svg);
            const data = preview ? undefined : bytes.buffer;
            if (isGfx3) {
                text += generateGfx3Data(data_id, data, true, arduino) + "\r\n";
                text += `static ${gfx3StreamType(arduino)} ${id}_stream\r\n    (${gfx3StreamArguments(data_id, true, arduino)});\r\n`;
                text += `static gfx::svg_image_decoder ${id}_decoder\r\n    (${id}_stream, ${ident}_allocator);\r\n`;
                text += `gfx::vector_image ${id}\r\n    (${id}_decoder, ${ident}_allocator);\r\n`;
            } else {
                text += generateStringLiteral(data_id, data, isGfx, arduino) + "\r\n";
                if (isGfx) {
                    text += `gfx::const_buffer_stream ${id}\r\n    ((const uint8_t*)${data_id}, ${bytes.length});\r\n`;
                }
            }
        }
        definitions.push(text);
    }
    let impl = definitions.join("\r\n");
    if (isGfx3 && isVector) {
        impl = `static gfx::allocator ${ident}_allocator = gfx::default_allocator();\r\n\r\n${impl}\r\n`;
        impl += `gfx::gfx_result ${ident}_initialize(gfx::allocator& alloc) {\r\n`;
        impl += "    gfx::svg_image_decoder* const decoders[] = {\r\n";
        impl += items.map(({ id }) => `        &${id}_decoder`).join(",\r\n") + "\r\n    };\r\n";
        impl += "    // give back what an earlier call took, to where it came from\r\n";
        impl += "    for (gfx::svg_image_decoder* decoder : decoders) decoder->deinitialize();\r\n";
        impl += `    ${ident}_allocator = alloc;\r\n`;
        impl += "    for (gfx::svg_image_decoder* decoder : decoders) {\r\n";
        impl += "        const gfx::gfx_result result = decoder->initialize();\r\n";
        impl += "        if (result != gfx::gfx_result::success) return result;\r\n";
        impl += "    }\r\n    return gfx::gfx_result::success;\r\n}\r\n";
    }

    let usage = "";
    if (isGfx3 && items.length > 0) {
        const id = items[0].id;
        if (isVector) {
            usage += `if (${ident}_initialize() == gfx::gfx_result::success) {\r\n`;
            usage += `    gfx::draw::fast_image(destination, gfx::spoint16(0, 0), ${id}, ${id}_scale);\r\n`;
            usage += "}\r\n";
        } else {
            usage += `gfx::draw::fast_icon(destination, gfx::spoint16(0, 0), ${id}, color);\r\n`;
        }
    }
    return assembleFiles({
        identifier: ident, page: "icon-pack", outputType, arduino, separate: options.separate, usage, declarations: decl, implementation: impl
    });
}
