// Puts a project together: the screens, what was imported, and whatever the platform needs.
//
// To add a platform, make an object like desktop or espidf, and put it in TARGETS:
//   id, label
//   folder, or folderOf(options)   where the screens go
//   generate(project, name)        its own files: [{ path, text, yours }]. yours is for what the
//                                  user changes, and is left out of an update
//   problems(project)              optional: what's wrong, as text
//   readme(name, options)          how to build it
//   arduino                        true if data has to be read from PROGMEM
import { strToU8, zipSync } from 'fflate';
import { generateUi, survey } from './ui';
import { generateAssets } from './assets';
import { desktop } from './desktop';
import { espidf } from './espidf';
import { toFile } from '../assets';

export const projectNameError = (t) => /^[A-Za-z][A-Za-z0-9_]*$/.test(t) && t !== "test" ? undefined : "Letters, digits and underscores, beginning with a letter";

const none = { id: "none", label: "None (only the UI files)", folder: "", generate: () => [], readme: () => `There's nothing here for any platform. Add these files to a project that has [uix](https://github.com/codewitch-honey-crisis/uix) 2 or later, and give \`ui::initialize()\` your display:

\`\`\`cpp
#include "ui.hpp"

static ui::display_type lcd({ui::width, ui::height}, ui::display_palette());
// ...give it its buffers and a flush callback, and then
ui::initialize(lcd);
for (;;) lcd.update();
\`\`\`
` };
export const TARGETS = [none, desktop, espidf];
export const COMING = ["Arduino", "Zephyr"];
export const targetOf = (project) => TARGETS.find((t) => t.id === project.target.id) ?? none;

export const generate = (project, { preview = false } = {}) => {
    const target = targetOf(project), { options } = project.target;
    const found = survey(project), problems = [...found.problems, ...(target.problems?.(project) ?? [])];
    const folder = target.folderOf?.(options) ?? target.folder;
    const inFolder = (f) => ({ ...f, path: folder ? `${folder}/${f.path}` : f.path });
    const files = [
        ...generateUi(project, found).map(inFolder),
        ...generateAssets(project, { arduino: target.arduino, preview }).map(inFolder),
        ...target.generate(project, project.name),
    ];
    const yours = files.filter((f) => f.yours).map((f) => f.path);
    files.push({ path: "README.md", text: `# ${project.name}

Made with the [UIX designer](https://codewitch-honey-crisis.github.io/uix_web/designer/). To change it there, open \`${project.name}.uix.json\`.

${target.readme(project.name, options)}
## When you change the design

Choose Download, and then "Download only the changes". Unzip that over this folder. It leaves out the files that are yours to change:

${yours.map((p) => `- \`${p}\``).join("\n") || "- (there are none)"}

Everything else is written again each time. If you name a new event handler in the designer, write it in \`ui_events.cpp\` yourself. If you change the platform or the board, download the whole project again.
`, yours: true });
    return { files, problems };
};
// update leaves out what's the user's
export const zipProject = (project, { update = false } = {}) => {
    const { files, problems } = generate(project);
    const tree = {};
    for (const f of files) if (!update || !f.yours) tree[`${project.name}/${f.path}`] = strToU8(f.text);
    tree[`${project.name}/${project.name}.uix.json`] = strToU8(toFile(project));
    return { bytes: zipSync(tree, { level: 6 }), problems };
};
