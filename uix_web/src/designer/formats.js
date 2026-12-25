// The kinds of pixel that a display can have. module is which wasm module draws it (UIX_FORMATS in
// wasm/CMakeLists.txt), and cpp is its type in gfx. ("e" is where the byte order goes)
export const FORMATS = [
    { id: "rgb16", label: "16-bit color (RGB565)", module: "rgb16", bits: 16, cpp: "gfx::rgb_pixel<16, gfx::endian::$e>" },
    { id: "rgb18", label: "18-bit color (RGB666)", module: "rgb18", bits: 24, cpp: "gfx::rgb666_pixel<gfx::endian::$e>" },
    { id: "rgb24", label: "24-bit color (RGB888)", module: "rgb24", bits: 24, cpp: "gfx::rgb_pixel<24, gfx::endian::$e>" },
    { id: "rgb8", label: "8-bit color (RGB332)", module: "rgb8", bits: 8, cpp: "gfx::rgb_pixel<8>" },
    { id: "gsc8", label: "8-bit gray", module: "gsc8", bits: 8, cpp: "gfx::gsc_pixel<8>" },
    { id: "gsc4", label: "4-bit gray", module: "gsc4", bits: 4, cpp: "gfx::gsc_pixel<4>" },
    { id: "gsc2", label: "2-bit gray", module: "gsc2", bits: 2, cpp: "gfx::gsc_pixel<2>" },
    { id: "gsc1", label: "Black and white, 1-bit", module: "gsc1", bits: 1, cpp: "gfx::gsc_pixel<1>" },
    // (a palette of fewer colors looks the same in a module for more)
    { id: "indexed1", label: "Palette, 2 colors", module: "indexed4", bits: 1, colors: 2, cpp: "gfx::indexed_pixel<1>" },
    { id: "indexed2", label: "Palette, 4 colors", module: "indexed4", bits: 2, colors: 4, cpp: "gfx::indexed_pixel<2>" },
    { id: "indexed4", label: "Palette, 16 colors", module: "indexed4", bits: 4, colors: 16, cpp: "gfx::indexed_pixel<4>" },
    { id: "indexed8", label: "Palette, 256 colors", module: "indexed8", bits: 8, colors: 256, cpp: "gfx::indexed_pixel<8>" },
];
export const formatOf = (display) => FORMATS.find((f) => f.id === display.format) ?? FORMATS[0];

// Colors to start from. They're what the panels look like, more or less: set them to what yours is
export const PALETTES = [
    { name: "Black, white", format: "indexed1", colors: ["#000000", "#ffffff"] },
    { name: "Black, white, red e-paper", format: "indexed2", colors: ["#000000", "#ffffff", "#c8202a"] },
    { name: "Black, white, yellow e-paper", format: "indexed2", colors: ["#000000", "#ffffff", "#e6b800"] },
    { name: "Black, white, yellow, red e-paper", format: "indexed2", colors: ["#000000", "#ffffff", "#e6b800", "#c8202a"] },
    { name: "Seven color e-paper", format: "indexed4", colors: ["#000000", "#ffffff", "#2f8f4e", "#2f4fa8", "#c03a2b", "#e8c93a", "#d9762b"] },
    { name: "Six color e-paper", format: "indexed4", colors: ["#000000", "#ffffff", "#e8c93a", "#c03a2b", "#2f4fa8", "#2f8f4e"] },
];
// (every entry has to be something. The first that's nearest is what's used, so repeats never are)
export const fullPalette = (display) => {
    const { colors } = formatOf(display);
    if (!colors) return [];
    const given = display.palette.length ? display.palette : ["#000000", "#ffffff"];
    return Array.from({ length: colors }, (_, i) => given[i] ?? given[0]);
};
