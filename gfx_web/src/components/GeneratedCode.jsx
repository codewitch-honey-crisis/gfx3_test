import CodeBlock from './CodeBlock';

// The preview at the end of every generator: the header, and the source file if there is one.
// note: something to say about how much of each is shown
const GeneratedCode = ({ language, header, headerName, headerNote, source, sourceName, sourceNote }) => (
    <section className="generated">
        <h2>Preview</h2>
        <h3>{headerName}{headerNote && (<span className="detail"> ({headerNote})</span>)}</h3>
        <CodeBlock language={language}>{header}</CodeBlock>
        {source !== undefined && (<>
            <h3>{sourceName}{sourceNote && (<span className="detail"> ({sourceNote})</span>)}</h3>
            <CodeBlock language={language}>{source}</CodeBlock>
        </>)}
    </section>
);
export default GeneratedCode;
