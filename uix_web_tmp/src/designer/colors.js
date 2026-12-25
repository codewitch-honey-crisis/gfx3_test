// Colors are "#rrggbbaa", or "#rrggbb" for a palette's
export const channels = (color) => [1, 3, 5, 7].map((i) => i < color.length ? parseInt(color.slice(i, i + 2), 16) : 255);
export const toNumber = (color) => { const [r, g, b, a] = channels(color); return ((r << 24) | (g << 16) | (b << 8) | a) >>> 0; };
export const css = (color) => color;
export const withAlpha = (color, alpha) => color.slice(0, 7) + Math.max(0, Math.min(255, Math.round(alpha))).toString(16).padStart(2, "0");
