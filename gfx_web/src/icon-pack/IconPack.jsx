import { lazy, Suspense } from 'react';
import Layout from '../Layout.jsx';
const IconPackGenerator = lazy(() => import('../components/IconPackGenerator.jsx'));

function IconPack() {
    return (
        <Layout current="icon-pack">
            <h1>Icon pack generator</h1>
            <Suspense fallback={<p>Loading...</p>}>
                <IconPackGenerator />
            </Suspense>
        </Layout>
    );
}

export default IconPack;
