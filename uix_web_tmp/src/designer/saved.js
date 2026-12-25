// What was being worked on, kept in the browser. (It has files in it, so it's too big for localStorage)
const open = () => new Promise((resolve, reject) => {
    const r = indexedDB.open("uix_designer", 1);
    r.onupgradeneeded = () => r.result.createObjectStore("projects");
    r.onsuccess = () => resolve(r.result);
    r.onerror = () => reject(r.error);
});
const run = async (mode, use) => {
    const db = await open();
    try {
        return await new Promise((resolve, reject) => {
            const t = db.transaction("projects", mode), r = use(t.objectStore("projects"));
            t.oncomplete = () => resolve(r.result);
            t.onerror = () => reject(t.error);
        });
    } finally { db.close(); }
};
export const saveLast = (text) => run("readwrite", (s) => s.put(text, "last"));
export const loadLast = () => run("readonly", (s) => s.get("last"));
