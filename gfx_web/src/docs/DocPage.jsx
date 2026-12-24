import { useState, useEffect } from 'react';
import Markdown from 'react-markdown';
import rehypeRaw from 'rehype-raw';
import remarkGfm from 'remark-gfm';
import CodeBlock from '../components/CodeBlock.jsx';

// Where the documentation is: GFX 3's. When it's published with the library itself, this is
// https://raw.githubusercontent.com/codewitch-honey-crisis/gfx/refs/heads/master/docs/
const DOCS_ROOT = "https://raw.githubusercontent.com/codewitch-honey-crisis/gfx3_test/refs/heads/main/gfx/docs/";
// the same folder, for files that aren't pages of it
const DOCS_BROWSE = "https://github.com/codewitch-honey-crisis/gfx3_test/blob/main/gfx/docs/";

const isAbsolute = (url) => /^[a-z][a-z0-9+.-]*:/i.test(url);

// "drawing.md#4.3" is the page drawing.md, at the anchor 4.3
const splitPath = (path) => {
  const hash = path.indexOf("#");
  return hash < 0 ? [path, ""] : [path.substring(0, hash), path.substring(hash + 1)];
}

const DocPage = () => {
  const params = new URLSearchParams(document.location.search);
  const [page, anchor] = splitPath(params.get("path") || "index.md");
  const [content, setContent] = useState(null)
  const [error, setError] = useState("");

  useEffect(() => {
    let current = true;
    fetch(new URL(page, DOCS_ROOT))
      .then((res) => {
        if (!res.ok) throw new Error(`${page} couldn't be loaded (${res.status})`);
        return res.text();
      })
      .then((text) => { if (current) setContent(text); })
      .catch((err) => { if (current) setError(err.message || String(err)); });
    return () => { current = false; };
  }, [page])

  // the browser can't find the anchor for itself, since it's not there until the page is
  useEffect(() => {
    if (content && anchor) document.getElementsByName(anchor)[0]?.scrollIntoView();
  }, [content, anchor])

  if (error) return <p className="error">Error: {error}</p>
  if (!content) return <p>Loading...</p>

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
            if (isAbsolute(href)) return <a href={href} {...rest} />
            const [file, place] = splitPath(href);
            if (file && !file.endsWith(".md")) return <a href={new URL(href, DOCS_BROWSE).href} {...rest} />
            const path = (file || page) + (place ? `#${place}` : "");
            return <a href={`?path=${encodeURIComponent(path)}`} {...rest} />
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
