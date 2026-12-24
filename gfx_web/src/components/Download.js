// Saves generated text to the user's computer.
// The link has to be made outside React's normal rendering sequence, because the files
// are generated and downloaded in one click. It's a bit kludgy, but it works.
const downloadFile = ({ name, text }) => {
    const url = URL.createObjectURL(new Blob([text], { type: "text/plain" }));
    const alink = document.createElement("a");
    alink.download = name;
    alink.href = url;
    alink.click();
    setTimeout(() => URL.revokeObjectURL(url), 500);
}
// files: [{ name, text }]. Browsers can drop a download that starts in the same instant
// as another, so they're spaced out. (They may ask before allowing more than one.)
export const downloadFiles = (files) => {
    files.forEach((file, i) => {
        if (i === 0) downloadFile(file);
        else setTimeout(() => downloadFile(file), i * 250);
    });
}
