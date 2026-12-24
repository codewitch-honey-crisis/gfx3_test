import Layout from './Layout.jsx';

function Home() {
  return (
    <Layout>
      <h1>GFX</h1>
      <p>A graphics library for small devices and their displays, in C++. These are its documentation, and tools that turn files into code for it.</p>
      <ul className="toolList">
        <li>
          <a href="./docs/index.html">Documentation</a>
          <p>How to use GFX 3, with samples.</p>
        </li>
        <li>
          <a href="./header/index.html">Header generator</a>
          <p>Embeds an image or a font in your program.</p>
        </li>
        <li>
          <a href="./icon-pack/index.html">Icon pack generator</a>
          <p>Makes a set of icons, at the size you need, from Font Awesome.</p>
        </li>
        <li>
          <a href="./svg-gen/index.html">SVG/TVG generator</a>
          <p>Turns a vector image into a function that draws it.</p>
        </li>
      </ul>
    </Layout>
  );
}

export default Home;
