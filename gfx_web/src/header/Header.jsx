import { lazy, Suspense } from 'react';
import Layout from '../Layout.jsx';
const HeaderGenerator = lazy(() => import('../components/HeaderGenerator.jsx'));

function Header() {
    return (
        <Layout current="header">
            <h1>Header generator</h1>
            <Suspense fallback={<p>Loading...</p>}>
                <HeaderGenerator />
            </Suspense>
        </Layout>
    );
}

export default Header;
