# uix notes

The plan is `../uix 2.0 plan.md`, and the history is in `../NOTES.md`.

## Docs

`docs/` has a page for each topic, made like gfx's. `tests/docs/check_docs.py` compiles every example in them, so run it when the API changes.

Still to be done, once the API review is over:

- **Pictures**, drawn by a sample program as gfx's are. The ones that would help the most: each control in the control reference, the two themes side by side, the three `image_fit`s, and a panel in slices for `cover()`.
- `cover()`, `placed()` and `paint_controls()` are explained in section 8.5, with an example of each way to override a panel's `on_paint()`. The doc comments have the short version. If the names still aren't clear after that, it's the names that need changing.
- The website's docs page reads gfx's docs only (`DOCS_ROOT` in `gfx_web/src/docs/DocPage.jsx`).
