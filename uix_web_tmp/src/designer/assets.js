// The files that were imported: their bytes, and the bitmaps that icons are made into
import { resampleToBitDepth } from './gfx_web/Icons';
import { gfx3SvgDimensions, gfx3Warnings, jpgInfo } from './gfx_web/HeaderGen';
import fontUrl from './Poppins-Latin.ttf?url';
import { FONT_ID } from './model';

const KINDS = {
    ttf: ["font", "ttf", "font/ttf"], otf: ["font", "ttf", "font/otf"], vlw: ["font", "vlw", ""], fon: ["font", "fon", ""],
    png: ["image", "png", "image/png"], jpg: ["image", "jpg", "image/jpeg"], jpeg: ["image", "jpg", "image/jpeg"],
    svg: ["image", "svg", "image/svg+xml"], tvg: ["image", "tvg", ""],
};
const extension = (name) => name.slice(name.lastIndexOf(".") + 1).toLowerCase();
export const kindOfFile = (name) => KINDS[extension(name)];
export const ACCEPT = Object.keys(KINDS).map((e) => `.${e}`).join(",");
// whether it's drawn from outlines, at any size, or from pixels
export const isVector = (asset) => ["ttf", "svg", "tvg"].includes(asset.format);
export const describe = (asset) => `${isVector(asset) ? "vector" : "raster"} ${asset.kind}, ${asset.file.split(".").pop().toUpperCase()}`;
export const mimeOf = (asset) => kindOfFile(asset.file)?.[2] ?? "";

class Store {
    files = new Map();
    bitmaps = new Map();
    urls = new Map();
    bytes(id) { return this.files.get(id); }
    put(id, bytes) {
        this.files.set(id, bytes);
        URL.revokeObjectURL(this.urls.get(id));
        this.urls.delete(id);
        for (const k of this.bitmaps.keys()) if (k.startsWith(`${id}:`)) this.bitmaps.delete(k);
    }
    clear() {
        for (const u of this.urls.values()) URL.revokeObjectURL(u);
        this.files.clear();
        this.bitmaps.clear();
        this.urls.clear();
    }
    url(asset) {
        if (!this.files.has(asset.id)) return undefined;
        if (!this.urls.has(asset.id)) this.urls.set(asset.id, URL.createObjectURL(new Blob([this.files.get(asset.id)], { type: mimeOf(asset) })));
        return this.urls.get(asset.id);
    }
    bitmap(a) { return this.bitmaps.get(`${a.id}:${a.height}:${a.bits}`); }
    // The font that a new project has
    async defaultFont() {
        if (this.files.has(FONT_ID)) return;
        const response = await fetch(fontUrl);
        if (!response.ok) throw new Error("The font that comes with the designer couldn't be loaded");
        this.put(FONT_ID, new Uint8Array(await response.arrayBuffer()));
    }
    // makes the bitmaps that icons need and don't have yet. Returns whether there were any
    async prepare(assets) {
        const wanted = assets.filter((a) => a.kind === "icon" && !this.bitmap(a) && this.files.has(a.id));
        for (const a of wanted) this.bitmaps.set(`${a.id}:${a.height}:${a.bits}`, await rasterize(this.url(a), a));
        return wanted.length > 0;
    }
}
export const store = new Store();

const loadImage = (url) => new Promise((resolve, reject) => {
    const image = new Image();
    image.onload = () => resolve(image);
    image.onerror = () => reject(new Error("The browser can't read this picture"));
    image.src = url;
});
export const iconSize = (a) => ({ width: Math.max(1, Math.round(a.height * a.ratio)), height: a.height });
// An icon is only alpha. A picture with none is taken to be dark on light
const rasterize = async (url, a) => {
    const { width, height } = iconSize(a);
    const canvas = document.createElement("canvas");
    canvas.width = width;
    canvas.height = height;
    const context = canvas.getContext("2d", { willReadFrequently: true });
    const source = await loadImage(url);
    context.imageSmoothingQuality = "high";
    context.drawImage(source, 0, 0, width, height);
    const { data } = context.getImageData(0, 0, width, height);
    let solid = true;
    for (let i = 3; i < data.length && solid; i += 4) solid = data[i] > 250;
    if (solid) for (let i = 0; i < data.length; i += 4) data[i + 3] = 255 - Math.round(0.299 * data[i] + 0.587 * data[i + 1] + 0.114 * data[i + 2]);
    return { width, height, data: new Uint8Array(resampleToBitDepth(data.buffer, a.bits)) };
};
// Reads a file: { asset, bytes, warnings }, or throws what to tell the user
export const readFile = async (file) => {
    const kind = kindOfFile(file.name);
    if (!kind) throw new Error(`${file.name}: only fonts (TTF, OTF, VLW, FON) and pictures (PNG, JPEG, SVG, TVG) can be used`);
    const bytes = new Uint8Array(await file.arrayBuffer());
    const asset = { kind: kind[0], format: kind[1], file: file.name };
    const info = { name: file.name, type: kind[2], size: bytes.length };
    const warnings = gfx3Warnings(info, bytes.buffer);
    if (asset.kind === "image") {
        const size = await imageSize(asset, bytes);
        if (size) Object.assign(asset, { width: size.width, height: size.height });
    }
    return { asset, bytes, warnings };
};
const imageSize = async (asset, bytes) => {
    if (asset.format === "jpg") return jpgInfo(bytes.buffer);
    if (asset.format === "svg") return gfx3SvgDimensions(new TextDecoder().decode(bytes));
    if (asset.format === "png" && bytes.length > 24) {
        const view = new DataView(bytes.buffer);
        return { width: view.getUint32(16), height: view.getUint32(20) };
    }
    return undefined;  // (gfx says, for a TVG)
};
// An icon made from an image, that a browser can draw
export const canBeIcon = (asset) => asset.kind === "image" && asset.format !== "tvg";

// ---- the project's file ----
const toBase64 = (bytes) => {
    let s = "";
    for (let i = 0; i < bytes.length; i += 0x8000) s += String.fromCharCode(...bytes.subarray(i, i + 0x8000));
    return btoa(s);
};
const fromBase64 = (text) => Uint8Array.from(atob(text), (c) => c.charCodeAt(0));
export const toFile = (project) => JSON.stringify({
    uix_designer: project.version, project, files: Object.fromEntries(project.assets.filter((a) => store.bytes(a.id)).map((a) => [a.id, toBase64(store.bytes(a.id))]))
}, null, 1);
export const fromFile = (text) => {
    let data;
    try { data = JSON.parse(text); } catch { throw new Error("That isn't a designer project"); }
    if (!data?.uix_designer || !data.project?.screens?.length) throw new Error("That isn't a designer project");
    if (data.uix_designer > 1) throw new Error("That project is from a newer designer than this one");
    store.clear();
    for (const [id, text] of Object.entries(data.files ?? {})) store.put(Number(id), fromBase64(text));
    return data.project;
};
