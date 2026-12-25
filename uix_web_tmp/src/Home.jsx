import Layout from './Layout.jsx';
import logo from './assets/logo.svg';
import gallery from './assets/gallery.png';

function Home() {
  return (
    <Layout>
      <div className="intro">
        <div>
          <img className="logo" src={logo} alt="" width="472" height="384" />
          <h1>UIX</h1>
          <p>A user interface library for small devices and their displays, in C++. It has labels, buttons, sliders, gauges, lists, graphs and more, with touch, keyboards, joypads, scrolling and themes, and it draws them with <a href="https://github.com/codewitch-honey-crisis/gfx">GFX</a>.</p>
          <ul className="toolList">
            <li>
              <a href="./designer/index.html">Designer</a>
              <p>Lay out screens with the mouse, try them in the browser, and download the C++ for Windows, Linux or an ESP32.</p>
            </li>
            <li>
              <a href="./docs/index.html">Documentation</a>
              <p>How to use UIX 2, with pictures and examples.</p>
            </li>
          </ul>
        </div>
        <img src={gallery} width="640" height="396" alt="UIX's controls, in its dark theme and its light one" />
      </div>
    </Layout>
  );
}

export default Home;
