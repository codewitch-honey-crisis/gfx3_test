# uix_web_tmp

This is the start of the new uix web. It's gfx_web's frame and docs page, without gfx's tools.

```
npm install
npm run dev
```

The docs are read from GitHub, so what's shown is what's been pushed. To see your own copy, serve the repository with
anything that allows CORS, and say where it is:

```
npx http-server .. --cors -p 8099
VITE_DOCS_REPO=http://localhost:8099/ npm run dev
```

`src/assets/logo.svg` and `src/assets/gallery.png` are copies of `uix/logo.svg` and `uix/docs/images/gallery.png`.
