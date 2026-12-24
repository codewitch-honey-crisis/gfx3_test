import { Light as SyntaxHighlighter } from 'react-syntax-highlighter';
import c from 'react-syntax-highlighter/dist/esm/languages/hljs/c';
import cmake from 'react-syntax-highlighter/dist/esm/languages/hljs/cmake';
import cpp from 'react-syntax-highlighter/dist/esm/languages/hljs/cpp';
import ini from 'react-syntax-highlighter/dist/esm/languages/hljs/ini';

SyntaxHighlighter.registerLanguage('c', c);
SyntaxHighlighter.registerLanguage('cmake', cmake);
SyntaxHighlighter.registerLanguage('cpp', cpp);
SyntaxHighlighter.registerLanguage('ini', ini);

// Code, wherever it's shown. Its colors are in index.css, so they go with the theme
const CodeBlock = ({ language, children }) => (
    <SyntaxHighlighter language={language} useInlineStyles={false}>{children}</SyntaxHighlighter>
);
export default CodeBlock;
