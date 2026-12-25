// What there is to put on a screen, and what each has to set. It's the only list: the toolbox, the
// properties, what's sent to the wasm module and the C++ all come from it.
//
// A property: n is its name in uix, k the kind, d what uix begins with (it isn't generated when it's
// still that), and label what it's called here. They're set in this order, in both places, so what
// another depends on comes before it: a range before the value that's in it.
const JUSTIFY = ["top_left", "top_center", "top_right", "center_left", "center", "center_right", "bottom_left", "bottom_center", "bottom_right"];
const words = (names) => names.map((n) => [n.replaceAll("_", " "), n]);
const enumeration = (n, label, type, names, d, more) => ({ n, k: "enum", label, type, options: words(names), d, ...more });

const TEXT = [
    { n: "text", k: "text", label: "Text", d: "", cat: "Text" },
    { n: "font", k: "font", label: "Font", d: 0, cat: "Text" },
    { n: "font_size", k: "int", label: "Font size", d: 0, min: 0, max: 500, cat: "Text", zero: "fits the control" },
    enumeration("text_justify", "Alignment", "uix::text_justify", JUSTIFY, 4, { cat: "Text" }),
];
const TEXT_ORIENTATION = enumeration("text_orientation", "Direction", "uix::text_orientation", ["horizontal", "vertical_up", "vertical_down"], 0, { cat: "Text" });
const MARGINS = { n: "margins", k: "ints", label: "Margins", parts: ["left", "top", "right", "bottom"], d: [0, 0, 0, 0], cat: "Text" };
const ICON = [
    { n: "icon", k: "icon", label: "Icon", d: 0, cat: "Icon" },
    enumeration("icon_side", "Side of the text", "uix::icon_side", ["left", "right", "top", "bottom"], 0, { cat: "Icon", part: true }),
    { n: "icon_gap", k: "int", label: "Gap", d: 4, min: 0, max: 200, cat: "Icon", part: true },
];
const RANGE = [
    { n: "range", k: "ints", label: "Range", parts: ["minimum", "maximum"], d: [0, 100], cat: "Value" },
    { n: "step", k: "int", label: "Step", d: 1, min: 1, max: 1e9, cat: "Value" },
    { n: "value", k: "int", label: "Value", d: 0, min: -2e9, max: 2e9, cat: "Value" },
];
const ORIENTATION = enumeration("orientation", "Direction", "uix::uix_orientation", ["horizontal", "vertical"], 0, { cat: "Layout" });
const ANGLES = { n: "angles", k: "ints", label: "Angles", parts: ["start", "sweep"], d: [135, 270], cat: "Look", angle: true };
const CACHE = { n: "cache", k: "bool", label: "Keep what's drawn", d: false, cat: "Memory", cache: true, hint: "Faster, for a copy of it in memory" };
const PANEL = [
    { n: "background", k: "paint", label: "Background", d: null, cat: "Look" },
    { n: "framed", k: "bool", label: "Framed", d: false, cat: "Look", hint: "Drawn as a box, in its theme" },
];
const ROWS = [
    { n: "font", k: "font", label: "Font", d: 0, cat: "Text", list: true },
    { n: "list_font_size", cpp: "font_size", k: "int", label: "Font size", d: 16, min: 1, max: 200, cat: "Text", list: true },
    { n: "row_height", k: "int", label: "Row height", d: 0, min: 0, max: 500, cat: "Layout", list: true, zero: "from the font" },
    { n: "items", k: "lines", label: "Rows", d: "", cat: "Value", list: true },
];
const PRESSED = ["click", "press", "release"];
const CHANGED = ["value_changed", "press", "release"];
const FOCUS = ["focus", "blur", "key_press", "key_release"];

// where a control's kind is in the toolbox, how big it begins, and what it begins with
export const CONTROLS = [
    { type: "label", label: "Label", group: "Common", size: [100, 24], props: [...TEXT, TEXT_ORIENTATION,
        enumeration("text_wrap", "Wrap", "uix::text_wrap", ["none", "character", "word"], 0, { cat: "Text" }),
        MARGINS, ...ICON,
        { n: "color", k: "paint", label: "Color", d: null, cat: "Look" },
        { n: "background", k: "paint", label: "Background", d: null, cat: "Look" },
        { n: "autosize", k: "bool", label: "Size to the text", d: false, cat: "Layout", hint: "The control is as big as its text. It needs a font size" }],
        events: [...PRESSED], start: { text: "$name", font_size: 16, text_justify: 3 } },
    { type: "button", label: "Button", group: "Common", size: [100, 36], container: true, props: [...TEXT, TEXT_ORIENTATION, { ...MARGINS, d: [6, 3, 6, 3] }, ...ICON],
        events: [...PRESSED, ...FOCUS], start: { text: "$name", font_size: 16 } },
    { type: "slider", label: "Slider", group: "Common", size: [140, 28], props: [...RANGE, ORIENTATION], events: [...CHANGED, ...FOCUS] },
    { type: "switch_control", label: "Switch", base: "switch", group: "Common", size: [56, 28], props: [{ n: "value", k: "bool", label: "On", d: false, cat: "Value" }, ORIENTATION], events: [...CHANGED, ...FOCUS] },
    { type: "progress_bar", label: "Progress bar", group: "Common", size: [140, 16], props: [...RANGE, ORIENTATION], events: [], start: { value: 50 } },
    { type: "knob", label: "Knob", group: "Common", size: [72, 72], props: [...RANGE, ANGLES], events: [...CHANGED, ...FOCUS] },
    { type: "gauge", label: "Gauge", group: "Common", size: [96, 96], props: [...RANGE, ANGLES,
        enumeration("pointer", "Pointer", "uix::gauge_pointer", ["arc", "needle", "both"], 0, { cat: "Look" }),
        { n: "marks", k: "int", label: "Marks", d: 0, min: 0, max: 255, cat: "Look" },
        { n: "line_width", k: "int", label: "Line width", d: 0, min: 0, max: 200, cat: "Look", zero: "a tenth of the gauge" }], events: [], start: { value: 50 } },
    { type: "list", label: "List", group: "Lists", size: [120, 100], props: [...ROWS,
        { n: "margin", k: "int", label: "Margin", d: 8, min: 0, max: 200, cat: "Layout" },
        { n: "lines", k: "bool", label: "Lines between rows", d: true, cat: "Look" },
        { n: "selectable", k: "bool", label: "Selectable", d: false, cat: "Value" },
        { n: "selected", k: "int", label: "Selected row", d: -1, min: -1, max: 1e6, cat: "Value" }], events: [...CHANGED, "click", ...FOCUS], start: { items: "First\nSecond\nThird", selectable: true } },
    { type: "drop_down", label: "Drop-down", group: "Lists", size: [130, 32], props: [...ROWS,
        { n: "hint", k: "text", label: "Hint", d: "", cat: "Text" },
        { n: "rows", k: "int", label: "Rows shown", d: 5, min: 1, max: 255, cat: "Layout" },
        { n: "selected", k: "int", label: "Selected row", d: -1, min: -1, max: 1e6, cat: "Value" }], events: [...CHANGED, ...FOCUS], start: { items: "First\nSecond\nThird", hint: "Choose" } },
    { type: "panel", label: "Panel", group: "Containers", size: [140, 100], container: true, props: PANEL, events: [...PRESSED], start: { framed: true } },
    { type: "scroll_panel", label: "Scroll panel", group: "Containers", size: [140, 100], container: true, scrolls: true, props: [...PANEL,
        { n: "margin", k: "int", label: "Margin", d: 0, min: 0, max: 500, cat: "Layout", hint: "Space after what's in it" },
        { n: "scroll_ways", k: "bools", label: "Scrolls", parts: ["across", "down"], d: [true, true], cat: "Layout" }], events: [...PRESSED], start: { framed: true } },
    { type: "image_box", label: "Image", group: "Pictures", size: [80, 80], props: [
        { n: "image", k: "image", label: "Image", d: 0, cat: "Look" },
        enumeration("fit", "Fit", "uix::image_fit", ["contain", "cover", "none"], 0, { cat: "Look" }),
        enumeration("rotation", "Rotation", "uix::rotation", ["none", "rotate90", "rotate180", "rotate270"], 0, { cat: "Look" }),
        { n: "background_color", k: "color", label: "Background", d: null, cat: "Look" }, CACHE], events: [...PRESSED] },
    { type: "icon_box", label: "Icon", group: "Pictures", size: [40, 40], props: [
        { n: "icon", k: "icon", label: "Icon", d: 0, cat: "Look" },
        enumeration("rotation", "Rotation", "uix::rotation", ["none", "rotate90", "rotate180", "rotate270"], 0, { cat: "Look" }),
        { n: "color", k: "paint", label: "Color", d: null, cat: "Look" }], events: [...PRESSED] },
    { type: "painter", label: "Painter", group: "Pictures", size: [80, 80], props: [
        { n: "opaque", k: "bool", label: "Paints every pixel", d: false, cat: "Look" }], events: ["paint", ...PRESSED] },
    { type: "graph", label: "Graph", group: "Data", size: [160, 90], props: [
        { n: "range", k: "ints", label: "Range", parts: ["minimum", "maximum"], d: [0, 100], cat: "Value" },
        { n: "line_width", k: "int", label: "Line width", d: 0, min: 0, max: 50, cat: "Look", zero: "from the height" },
        { n: "grid", k: "ints", label: "Grid", parts: ["across", "down"], d: [10, 10], cat: "Look" },
        { n: "grid_color", k: "color", label: "Grid color", d: null, cat: "Look" },
        { n: "background_color", k: "color", label: "Background", d: null, cat: "Look" },
        { n: "lines", k: "graph_lines", label: "Lines", d: [], cat: "Value" }, CACHE], events: [], start: { lines: [{ color: "#00c853ff", samples: 61 }, { color: "#ffa000ff", samples: 61 }] } },
    { type: "battery", label: "Battery", group: "Data", size: [46, 22], props: [
        { n: "level", k: "int", label: "Level", d: 100, min: 0, max: 100, cat: "Value" },
        { n: "low_level", k: "int", label: "Low at", d: 15, min: 0, max: 100, cat: "Value" },
        { n: "low_color", k: "color", label: "Color when low", d: null, cat: "Look" },
        { n: "charging", k: "bool", label: "Charging", d: false, cat: "Value" }, ORIENTATION], events: [], start: { level: 70 } },
    { type: "qr_code", label: "QR code", group: "Data", size: [90, 90], props: [
        { n: "correction", k: "enum", label: "Error correction", type: "uix::qr_correction", options: words(["low", "medium", "quartile", "high"]), d: 1, cat: "Value", part: true },
        { n: "text", k: "text", label: "Text", d: "", cat: "Value", checked: "correction" },
        { n: "color", k: "color", label: "Color", d: null, cat: "Look" },
        { n: "background_color", k: "color", label: "Background", d: null, cat: "Look" }], events: [...PRESSED], start: { text: "https://example.com" } },
    { type: "barcode", label: "Barcode", group: "Data", size: [140, 50], props: [
        { n: "type", k: "enum", label: "Kind", type: "uix::barcode_type", options: words(["code128", "ean13"]), d: 0, cat: "Value", part: true },
        { n: "text", k: "text", label: "Text", d: "", cat: "Value", checked: "type" }, ORIENTATION,
        { n: "color", k: "color", label: "Color", d: null, cat: "Look" },
        { n: "background_color", k: "color", label: "Background", d: null, cat: "Look" }], events: [...PRESSED], start: { text: "UIX-2" } },
];
const BY_TYPE = new Map(CONTROLS.map((c) => [c.type, c]));
export const schemaOf = (node) => BY_TYPE.get(node.type);
export const GROUPS = [...new Set(CONTROLS.map((c) => c.group))];
export const propOf = (node, name) => {
    const p = schemaOf(node).props.find((x) => x.n === name);
    return p && (node.props[name] === undefined ? p.d : node.props[name]);
};
export const acceptsKind = (node, kind) => schemaOf(node).props.find((p) => p.k === kind);
// uix's event_type, in its order
export const EVENT_TYPES = ["press", "move", "release", "cancel", "click", "value_changed", "enter", "leave", "focus", "blur", "key_press", "key_release"];

export const STATES = ["normal", "pressed", "disabled", "focused", "hovered"];
export const STYLE_FIELDS = [
    { n: "background", k: "paint", label: "Background", cat: "Box" },
    { n: "border", k: "paint", label: "Border", cat: "Box" },
    { n: "border_width", k: "int", label: "Border width", min: 0, max: 255, cat: "Box" },
    { n: "radius", k: "int", label: "Corner radius", min: 0, max: 255, cat: "Box" },
    { n: "foreground", k: "paint", label: "Text and icons", cat: "Colors" },
    { n: "accent", k: "paint", label: "Accent", cat: "Colors" },
    { n: "handle.background", k: "paint", label: "Handle", cat: "Handle" },
    { n: "handle.border", k: "paint", label: "Handle border", cat: "Handle" },
    { n: "handle.border_width", k: "int", label: "Handle border width", min: 0, max: 255, cat: "Handle" },
    { n: "handle.radius", k: "int", label: "Handle radius", min: 0, max: 255, cat: "Handle" },
    { n: "track_radius", k: "int", label: "Track radius", min: 0, max: 255, cat: "Handle" },
    { n: "shadow_color", k: "color", label: "Shadow color", cat: "Shadow" },
    { n: "shadow.offset", k: "ints", label: "Shadow offset", parts: ["x", "y"], d: [0, 2], cat: "Shadow" },
    { n: "shadow.blur", k: "int", label: "Shadow blur", min: 0, max: 100, d: 6, cat: "Shadow" },
    { n: "shadow.spread", k: "int", label: "Shadow spread", min: -100, max: 100, d: 0, cat: "Shadow" },
    { n: "shadow.inset", k: "bool", label: "Shadow inside", d: false, cat: "Shadow" },
];
export const FITS = ["across", "down", "diagonal", "outward"];
// A paint is null, a color, or { stops: [{ at, color }], fit }
export const isGradient = (p) => p !== null && typeof p === "object";
// what a handler's called, unless the user says
export const defaultHandler = (node, event) => `on_${node.name}_${event === "value_changed" ? "changed" : event}`;
