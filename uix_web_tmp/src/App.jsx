import { BrowserRouter, Routes, Route } from "react-router-dom";
import Home from './Home.jsx';
import Docs from './docs/Docs.jsx'
import NoPage from './NoPage.jsx';
function App() {
  return (
    <BrowserRouter basename={import.meta.env.BASE_URL}>
      <Routes>
          <Route path="/" element={<Home />} />
          <Route path="/index.html" element={<Home />} />
          <Route path="/docs/" element={<Docs />} />
          <Route path="/docs/index.html" element={<Docs />} />
          <Route path="*" element={<NoPage />} />
      </Routes>
    </BrowserRouter>
  );
}

export default App;
