// The browser's keys, as uix's key_code and key_modifiers
const CODES = ["none", "character", "Enter", "Escape", "Tab", "Backspace", "Delete", "ArrowLeft", "ArrowRight", "ArrowUp", "ArrowDown", "Home", "End", "PageUp", "PageDown", "Insert", "next", "previous"];
const F1 = 18;
export const toKey = (e) => {
    const modifiers = (e.shiftKey ? 1 : 0) | (e.ctrlKey ? 2 : 0) | (e.altKey ? 4 : 0) | (e.metaKey ? 8 : 0);
    const f = /^F(\d+)$/.exec(e.key);
    if (f && Number(f[1]) <= 12) return { code: F1 + Number(f[1]) - 1, character: 0, modifiers };
    const code = CODES.indexOf(e.key);
    if (code > 1) return { code, character: 0, modifiers };
    return [...e.key].length === 1 ? { code: 1, character: e.key.codePointAt(0), modifiers } : undefined;
};
