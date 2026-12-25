import loading from '../assets/loading.svg';

// What's shown while something's on its way. designer/index.html has the same thing in it, for before
// there's any JavaScript
const Loading = ({ children = "Loading" }) => (
    <div className="loading" role="status"><img src={loading} alt="" width="96" height="96" /><p>{children}…</p></div>
);
export default Loading;
