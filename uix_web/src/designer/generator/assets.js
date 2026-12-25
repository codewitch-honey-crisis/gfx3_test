// Generates a .hpp and a .cpp for each font, picture and icon, with gfx_web's own generator
import { generateHeaderFiles } from '../gfx_web/HeaderGen';
import { assembleFiles, generateGfx3Data } from '../gfx_web/CGen';
import { mimeOf, store } from '../assets';

const generateIcon = (asset, arduino, preview) => {
    const b = store.bitmap(asset);
    if (!b) throw new Error(`${asset.name} hasn't been drawn yet`);
    const type = `gfx::${arduino ? "progmem_bitmap" : "const_bitmap"}<gfx::alpha_pixel<${asset.bits}>>`;
    let declarations = "#include <stdint.h>\n#include \"gfx_pixel.hpp\"\n#include \"gfx_bitmap.hpp\"\n\n";
    declarations += `/// @brief ${asset.file}, a ${b.width}x${b.height} icon\nextern const ${type} ${asset.name};\n`;
    let implementation = `${generateGfx3Data(`${asset.name}_data`, preview ? undefined : b.data.slice().buffer, false, arduino, Math.max(1, Math.ceil(b.width * asset.bits / 8)))}\n`;
    implementation += `const ${type} ${asset.name}\n    ({${b.width}, ${b.height}}, ${arduino ? `GFX_PROGMEM_ADDRESS(${asset.name}_data)` : `${asset.name}_data`});\n`;
    return assembleFiles({ identifier: asset.name, page: "header", outputType: "GFX3", arduino, separate: true, declarations, implementation, usage: `// gfx::draw::fast_icon(destination, gfx::spoint16(0, 0), ${asset.name}, color);\n` });
};
// preview leaves the data out, as it's a lot to look at
export const generateAssets = (project, { arduino = false, preview = false } = {}) => project.assets.flatMap((asset) => {
    const bytes = store.bytes(asset.id);
    if (!bytes) throw new Error(`The file for ${asset.name} is missing`);
    let f;
    if (asset.kind === "icon") f = generateIcon(asset, arduino, preview);
    else {
        const contents = bytes.slice().buffer;
        f = generateHeaderFiles({
            identifier: asset.name, fileInfo: { name: asset.file, type: mimeOf(asset), size: bytes.length }, outputType: "GFX3", separate: true, arduino,
            contents, data: preview ? undefined : contents
        });
    }
    const text = (t) => t.replaceAll("\r\n", "\n");
    return [{ path: `assets/${f.headerName}`, text: text(f.header) }, { path: `assets/${f.sourceName}`, text: text(f.source) }];
});
