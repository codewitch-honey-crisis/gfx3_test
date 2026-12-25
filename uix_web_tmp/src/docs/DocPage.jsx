import Loading from '../components/Loading.jsx';
import { useState, useEffect } from 'react';
import Markdown from 'react-markdown';
import rehypeRaw from 'rehype-raw';
import remarkGfm from 'remark-gfm';
import CodeBlock from '../components/CodeBlock.jsx';

// Where the documentation is: UIX 2's. When it's published with the library itself, the repository
// is codewitch-honey-crisis/uix, and LIBRARY is "". VITE_DOCS_REPO is for a copy of your own: see the readme
const REPO = import.meta.env.VITE_DOCS_REPO || "https://raw.githubusercontent.com/codewitch-honey-crisis/gfx3_test/refs/heads/main/";
// the same place, for files that aren't pages
const BROWSE = "https://github.com/codewitch-honey-crisis/gfx3_test/blob/main/";
const LIBRARY = "uix/";
const LIBRARY_ROOT = new URL(LIBRARY, REPO).href;
const DOCS_ROOT = new URL("docs/", LIBRARY_ROOT).href;

const isAbsolute = (url) => /^[a-z][a-z0-9+.-]*:/i.test(url);

// "drawing.md#4.3" is the page drawing.md, at the anchor 4.3
const splitPath = (path) => {
  const hash = path.indexOf("#");
  return hash < 0 ? [path, ""] : [path.substring(0, hash), path.substring(hash + 1)];
}

// What a page's links mean. They're relative to the page, which can be the readme, outside of docs
const linkTo = (href, page) => {
  if (isAbsolute(href)) return href;
  const [file, place] = splitPath(href);
  const url = new URL(file || page, file ? new URL(page, DOCS_ROOT) : DOCS_ROOT).href;
  if (!url.startsWith(LIBRARY_ROOT) || !url.endsWith(".md")) return BROWSE + url.substring(REPO.length);
  const path = url.startsWith(DOCS_ROOT) ? url.substring(DOCS_ROOT.length) : "../" + url.substring(LIBRARY_ROOT.length);
  return `?path=${encodeURIComponent(path + (place ? `#${place}` : ""))}`;
}

// a heading's anchor, as GitHub makes them
const textOf = (node) => node.type === "text" ? node.value : (node.children || []).map(textOf).join("");
const anchorOf = (node) => textOf(node).trim().toLowerCase().replace(/[^\p{L}\p{N}\s_-]/gu, "").replace(/\s/g, "-");

const DocPage = () => {
  const params = new URLSearchParams(document.location.search);
  const [page, anchor] = splitPath(params.get("path") || "index.md");
  const [content, setContent] = useState(null)
  const [error, setError] = useState("");

  useEffect(() => {
    let current = true;
    const url = new URL(page, DOCS_ROOT).href;
    // (the path's from the address bar, so it could be anything)
    if (!url.startsWith(LIBRARY_ROOT)) {
      setError(`${page} isn't part of the documentation`);
      return;
    }
    fetch(url)
      .then((res) => {
        if (!res.ok) throw new Error(`${page} couldn't be loaded (${res.status})`);
        return res.text();
      })
      .then((text) => { if (current) setContent(text); })
      .catch((err) => { if (current) setError(err.message || String(err)); });
    return () => { current = false; };
  }, [page])

  useEffect(() => {
    const title = content && /^# (.+)$/m.exec(content);
    if (title) document.title = title[1] === "UIX 2" ? "UIX Documentation" : `${title[1]} - UIX`;
  }, [content])

  // the browser can't find the anchor for itself, since it's not there until the page is. The pictures
  // above it push it down as they arrive, so it's gone to again, until the reader goes somewhere else
  useEffect(() => {
    if (!content || !anchor) return;
    const go = () => (document.getElementsByName(anchor)[0] || document.getElementById(anchor))?.scrollIntoView();
    const stop = () => document.removeEventListener("load", go, true);
    const moves = ["wheel", "touchstart", "keydown", "pointerdown"];
    go();
    document.addEventListener("load", go, true);
    moves.forEach((name) => window.addEventListener(name, stop, { passive: true }));
    return () => {
      stop();
      moves.forEach((name) => window.removeEventListener(name, stop));
    };
  }, [content, anchor])

  if (error) return <p className="error">Error: {error}</p>
  if (!content) return <Loading />

  return (
    <div className="doc">
      <Markdown
        remarkPlugins={[remarkGfm]}
        rehypePlugins={[rehypeRaw]}
        components={{
          a(props) {
            const { node, href, ...rest } = props
            // one with a name is a place to link to
            if (href === undefined) return <a {...rest} />
            return <a href={linkTo(href, page)} {...rest} />
          },
          h2(props) {
            const { node, ...rest } = props
            return <h2 id={anchorOf(node)} {...rest} />
          },
          h3(props) {
            const { node, ...rest } = props
            return <h3 id={anchorOf(node)} {...rest} />
          },
          img(props) {
            const { node, src, ...rest } = props
            return <img src={new URL(src, new URL(page, DOCS_ROOT)).href} {...rest} />
          },
          // a block of code brings its own <pre>
          pre(props) {
            const { className, children } = props.children.props;
            const match = /language-(\w+)/.exec(className || '')
            return <CodeBlock language={match ? match[1] : "text"}>{String(children).replace(/\n$/, '')}</CodeBlock>
          }
        }}
      >
        {content}
      </Markdown>
    </div>
  )
}
export default DocPage;
