# uix_web

UIX's website: the documentation, and the designer, which lays out screens and generates the C++ for them.

```
npm install
npm run dev
```

| | |
| --- | --- |
| `npm run dev` | The site, for working on it. |
| `npm run build` | The site, into `dist/`, with the WebAssembly that's there already. |
| `npm run wasm` | The WebAssembly, if what it's made from has changed. (`npm run wasm -- -Force` makes it anyway.) |
| `npm run site` | Both, in that order. **This is the one to publish with.** |

`dist/` can go on GitHub Pages as it is. It expects to be at `/uix_web/`. For anywhere else, set `UIX_WEB_BASE` first, to `/` or `/another_name/`.

## The documentation

It's read from GitHub, so what's shown is what's been pushed. To see your own copy, serve the repository with
anything that allows CORS, and say where it is:

```
npx http-server .. --cors -p 8099
VITE_DOCS_REPO=http://localhost:8099/ npm run dev
```

`src/assets/logo.svg` and `src/assets/gallery.png` are copies of `uix/logo.svg` and `uix/docs/images/gallery.png`.

## The designer

`src/designer/`:

| | |
| --- | --- |
| `schema.js` | Every control, and what each has to set. The toolbox, the properties, the WebAssembly's calls and the C++ all come from it. |
| `formats.js` | The kinds of pixel. |
| `model.js` | The project: plain data, never changed in place. |
| `engine.js` | What talks to the WebAssembly. |
| `Surface.jsx` | What the mouse does on the screen that's being designed. UIX draws the screen itself. |
| `generator/` | The C++. `ui.js` makes the screens, and each platform is an object in `TARGETS`, in `index.js`. |
| `gfx_web/` | Copies of gfx_web's generators. |
| `wasm/` | What `build-web.ps1` made. It's checked in, so the site builds without Emscripten. |

`public/icons/icons.json` is a copy of gfx_web's.

**To add a control:** put it in `schema.js`, and in `make()` in `wasm/src/designer.cpp`. If it has a setting that no other control has, that goes in `designer.cpp` as well.

**To add a platform:** write an object like the one in `generator/desktop.js`, and add it to `TARGETS`. There's a list of what it needs in `generator/index.js`.

## The WebAssembly

`wasm/` is UIX and GFX, compiled with Emscripten, once for each kind of pixel. `build-web.ps1` builds it. If there's no Emscripten in `.emsdk`, it gets it, which takes a while the first time. It needs git, CMake and Ninja, and finds the last two in Visual Studio if they aren't on the path. It works in PowerShell on Windows, and on Linux too.

It looks for UIX in `../uix`, with GFX beside that. If they're somewhere else, use `-UixDir`. If they aren't there at all, it gets UIX's release from GitHub (`UIX_GIT_TAG` in `wasm/CMakeLists.txt`).
