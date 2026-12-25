// (from the file it's in. The package's own index brings in every language there is, which is 500 files when it's being worked on)
import SyntaxHighlighter from 'react-syntax-highlighter/dist/esm/light';
import c from 'react-syntax-highlighter/dist/esm/languages/hljs/c';
import cmake from 'react-syntax-highlighter/dist/esm/languages/hljs/cmake';
import cpp from 'react-syntax-highlighter/dist/esm/languages/hljs/cpp';
import ini from 'react-syntax-highlighter/dist/esm/languages/hljs/ini';
import yaml from 'react-syntax-highlighter/dist/esm/languages/hljs/yaml';

SyntaxHighlighter.registerLanguage('c', c);
SyntaxHighlighter.registerLanguage('cmake', cmake);
SyntaxHighlighter.registerLanguage('cpp', cpp);
SyntaxHighlighter.registerLanguage('ini', ini);
SyntaxHighlighter.registerLanguage('yaml', yaml);

// Code, wherever it's shown. Its colors are in index.css, so they go with the theme
const CodeBlock = ({ language, children }) => (
    <SyntaxHighlighter language={language} useInlineStyles={false}>{children}</SyntaxHighlighter>
);
export default CodeBlock;
