// The project, with undo. Changes with the same key, close together, are one step
import { useCallback, useReducer } from 'react';

const LIMIT = 200;
const reducer = (s, a) => {
    switch (a.type) {
        case "change": {
            const next = a.change(s.present);
            if (next === s.present) return s;
            const joined = a.key !== undefined && a.key === s.key && a.at - s.at < 1000;
            return { past: joined ? s.past : [...s.past.slice(-LIMIT), s.present], present: next, future: [], key: a.key, at: a.at };
        }
        case "undo": return s.past.length ? { past: s.past.slice(0, -1), present: s.past.at(-1), future: [s.present, ...s.future] } : s;
        case "redo": return s.future.length ? { past: [...s.past, s.present], present: s.future[0], future: s.future.slice(1) } : s;
        case "open": return { past: [], present: a.project, future: [] };
        default: return s;
    }
};
export const useProject = (first) => {
    const [state, dispatch] = useReducer(reducer, undefined, () => ({ past: [], present: first(), future: [] }));
    const change = useCallback((f, key) => dispatch({ type: "change", change: f, key, at: performance.now() }), []);
    return {
        project: state.present, change, canUndo: state.past.length > 0, canRedo: state.future.length > 0,
        undo: useCallback(() => dispatch({ type: "undo" }), []), redo: useCallback(() => dispatch({ type: "redo" }), []),
        open: useCallback((project) => dispatch({ type: "open", project }), [])
    };
};
