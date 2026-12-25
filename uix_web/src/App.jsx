import { lazy, Suspense } from 'react';
import { BrowserRouter, Routes, Route } from "react-router-dom";
import Home from './Home.jsx';
import Loading from './components/Loading.jsx';
import NoPage from './NoPage.jsx';
// (each page only gets what it needs)
const Docs = lazy(() => import('./docs/Docs.jsx'));
const Designer = lazy(() => import('./designer/Designer.jsx'));
function App() {
  return (
    <BrowserRouter basename={import.meta.env.BASE_URL}>
      <Routes>
          <Route path="/" element={<Home />} />
          <Route path="/index.html" element={<Home />} />
          <Route path="/docs/" element={<Suspense fallback={<Loading />}><Docs /></Suspense>} />
          <Route path="/docs/index.html" element={<Suspense fallback={<Loading />}><Docs /></Suspense>} />
          <Route path="/designer/" element={<Suspense fallback={<Loading>Loading the designer</Loading>}><Designer /></Suspense>} />
          <Route path="/designer/index.html" element={<Suspense fallback={<Loading>Loading the designer</Loading>}><Designer /></Suspense>} />
          <Route path="*" element={<NoPage />} />
      </Routes>
    </BrowserRouter>
  );
}

export default App;
