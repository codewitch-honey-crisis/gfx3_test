import { lazy, Suspense } from 'react';
import Layout from '../Layout.jsx';
const SvgGenerator = lazy(() => import('../components/SvgGenerator.jsx'));

function SvgGen() {
    return (
        <Layout current="svg-gen">
            <h1>SVG/TVG generator</h1>
            <Suspense fallback={<p>Loading...</p>}>
                <SvgGenerator />
            </Suspense>
        </Layout>
    );
}

export default SvgGen;
