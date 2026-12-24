import logo from './assets/logo.svg';

const BASE = import.meta.env.BASE_URL;
const PAGES = [
  ["docs", "Documentation"],
  ["header", "Headers"],
  ["icon-pack", "Icon packs"],
  ["svg-gen", "SVG/TVG"]
];

// The frame around every page. current is the page's folder
function Layout({ current, children }) {
  return (
    <>
      <header className="siteBar">
        <div>
          <a href={`${BASE}index.html`}><img src={logo} alt="GFX home" /></a>
          <nav>
            {PAGES.map(([folder, title]) => (
              <a key={folder} href={`${BASE}${folder}/index.html`} aria-current={folder === current ? "page" : undefined}>{title}</a>
            ))}
            <a href="https://github.com/codewitch-honey-crisis/gfx">GitHub</a>
          </nav>
        </div>
      </header>
      <main>{children}</main>
    </>
  );
}

export default Layout;
