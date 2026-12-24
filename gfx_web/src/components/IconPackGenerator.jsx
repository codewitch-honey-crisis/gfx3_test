import React, { useMemo, useState, Suspense } from 'react';
import { isGfxType, sourceExtension, toIdentifier } from './CGen';
import FileButtons from './FileButtons';
import GeneratedCode from './GeneratedCode';
import IconBox from './IconBox';
import { generateIconPackFiles } from './IconPackGen';
import { filteredIcons, selectedIcons, computeBitmapsTotalBytes } from './Icons';
const generatePreview = (options) => {
    let result;
    let err;
    const promise = generateIconPackFiles({ ...options, preview: true })
        .then((response) => result = response, (error) => { err = error; })
    return {
        read() {
            if (err) {
                throw err;
            }
            if (!result) {
                throw promise;
            }
            return result;
        },
    };
};
const wrapPromise = (promise) => {
    let status = 'pending';
    let result;
    let data;
    const suspender = promise.then(
        (r) => {
            status = 'success';
            result = r;
        },
        (e) => {
            status = 'error';
            result = e;
        }
    );

    return {
        read() {
            if (status === 'pending') {
                throw suspender;
            } else if (status === 'error') {
                throw result;
            } else if (status === 'success') {
                return result;
            }
        },
    };
}

const fetchIcons = () => {
    console.log("fetching icons");
    const promise = fetch("../icons/icons.json")
        .then((res) => {
            if (!res.ok) {
                throw new Error(`HTTP error! Status: ${res.status}`);
            }
            return res.json();
        })
        .then((data) => data)
        .catch((error) => {
            console.error('Fetch error:', error);
            throw error;
        });

    return wrapPromise(promise);
}

const getGeneratedLanguage = (genType) => isGfxType(genType) ? "cpp" : "c";

const iconData = fetchIcons();
const IconPackGenerator = () => {

    const [genType, setGenType] = useState("C");
    const [moduleId, setModuleId] = useState("icons");
    const [clampAxis, setClampAxis] = useState("height");
    const [clampValue, setClampValue] = useState("32");
    const [bitDepth, setBitDepth] = useState("8");
    const [arduinoGen, setArduinoGen] = useState(false);
    const [separateGen, setSeparateGen] = useState(false);
    const [iconFilter, setIconFilter] = useState(undefined);

    const mapIcons = (icons) => {
        const keys = [];
        Object.keys(icons).forEach(function (key) {
            keys.push(key);
        })
        keys.sort();
        const mapdata = new Map();
        const result = [];
        var parser = new DOMParser();
        let di = 0;
        for (const k of keys) {
            if (k && k.length > 0) {
                const icon = icons[k];
                let search = "";
                if (icon.search && icon.search.terms) {
                    for (let i = 0; i < icon.search.terms.length; ++i) {
                        search += `${icon.search.terms[i]} `;
                    }
                }
                const entries = Object.entries(icon["svg"]);
                if (entries) {
                    for (const [key, value] of entries) {
                        if (value["raw"]) {
                            const svg = value["raw"];
                            let w = Math.ceil(value.width);
                            if (isNaN(w)) {
                                w = 512;
                            }
                            let h = Math.ceil(value.height);
                            if (isNaN(h)) {
                                h = 512;
                            }
                            let name = toIdentifier(k);

                            let safename = (key === "solid") ? name : `${name}_${key}`;
                            let j = 1;
                            while (mapdata.has(safename)) {
                                j++;
                                safename = name + j.toString(10);
                            }
                            name = safename;
                            const data = {
                                key: name,
                                index: di,
                                label: icon.label,
                                name: k,
                                width: w,
                                height: h,
                                svg: svg,
                                search: search
                            };
                            mapdata[name] = data;
                            result.push(data);
                            ++di;
                        }
                    };
                }
            }
        }
        return result;
    }


    const handleIconFilterChange = (evt) => {
        setIconFilter(evt.target.value);
    }
    const handleClampAxisChange = (evt) => {
        setClampAxis(evt.target.value);
    }
    const handleClampValueChange = (evt) => {
        setClampValue(evt.target.value);
    }
    const handleGenTypeChange = (evt) => {
        setGenType(evt.target.value);
    }
    const handleArduinoChange = (evt) => {
        setArduinoGen(evt.target.checked);
    }
    const handleSeparateChange = (evt) => {
        setSeparateGen(evt.target.checked);
    }
    const handleModuleChange = (evt) => {
        setModuleId(evt.target.value);
    }
    const handleBitDepthChange = (evt) => {
        setBitDepth(evt.target.value);
    }

    const icons = useMemo(() => mapIcons(iconData.read()));

    const [iconSel, setIconSel] = useState([]);
    const genOptions = {
        icons: icons,
        selected: iconSel,
        fileName: moduleId,
        bitDepth: parseInt(bitDepth),
        clampHeight: clampAxis !== "width" ? parseInt(clampValue) : undefined,
        clampWidth: clampAxis === "width" ? parseInt(clampValue) : undefined,
        outputType: genType,
        arduino: arduinoGen,
        separate: separateGen
    };
    const genAsync = generatePreview(genOptions);

    const handleIconSelectedChange = (node, evt) => {
        if (evt.target.checked) {
            const result = [];
            for (let i = 0; i < iconSel.length; ++i) {
                if (iconSel[i] !== node.index) {
                    result.push(iconSel[i])
                }
            }
            result.push(node.index);
            setIconSel(result);
        } else {
            const result = [];
            for (let i = 0; i < iconSel.length; ++i) {
                if (iconSel[i] !== node.index) {
                    result.push(iconSel[i])
                }
            }
            setIconSel(result);
        }

    }
    return (<>
        <table className="options">
            <tbody>
                <tr><td><label htmlFor="output">Output:</label></td><td><select id="output" value={genType} onChange={handleGenTypeChange}><option value="C">Raw C/++</option><option value="GFX2">GFX 2.x</option><option value="GFX3">GFX 3.x</option></select></td></tr>
                <tr><td><label htmlFor="arduino">Arduino:</label></td><td><input type="checkbox" id="arduino" onChange={handleArduinoChange} /></td></tr>
                <tr><td><label htmlFor="separate">Separate {sourceExtension(genType, arduinoGen)} file:</label></td><td><input type="checkbox" id="separate" checked={separateGen} onChange={handleSeparateChange} /></td></tr>
                <tr><td><label htmlFor="module">Module id:</label></td><td><input type="text" id="module" value={moduleId} onChange={handleModuleChange} /></td></tr>
                <tr><td><select aria-label="Which side to size" value={clampAxis} onChange={handleClampAxisChange}><option value="width">width</option><option value="height">height</option></select></td><td><input type="text" aria-label="Size in pixels" value={clampValue} onChange={handleClampValueChange} /></td></tr>
                <tr><td><label htmlFor="depth">Bit depth:</label></td><td><select id="depth" value={bitDepth} onChange={handleBitDepthChange}><option value="1">Monochrome</option><option value="2">2 bits/px</option><option value="4">4 bits/px</option><option value="8">8 bits/px</option><option value="0">vector</option></select></td></tr>
            </tbody>
        </table>
        {clampValue && clampValue > 0 && moduleId && moduleId.length > 0 && iconSel && iconSel.length > 0 && (
            <FileButtons separate={separateGen} sourceExtension={sourceExtension(genType, arduinoGen)} generate={() => generateIconPackFiles(genOptions)} />)
        }
        <h2>Choose icons</h2>
        <label className="filter">Filter:<input type="text" onChange={handleIconFilterChange} /></label>
        <IconContainer icons={filteredIcons(icons, iconFilter, iconSel)} selected={iconSel} filter={iconFilter} clampHeight={clampAxis === "height" ? clampValue : undefined} clampWidth={clampAxis === "width" ? clampValue : undefined} iconChange={handleIconSelectedChange} />
        <h2>Selected {iconSel.length}&nbsp;{iconSel.length === 1 ? "item" : "items"}
        {(bitDepth>0) && (<>&nbsp;({computeBitmapsTotalBytes(icons, iconSel, bitDepth, clampAxis !== "width" ? parseInt(clampValue) : undefined, clampAxis === "width" ? parseInt(clampValue) : undefined)}&nbsp;bytes)</>)}</h2>
        {iconSel.length === 0 && (<p>Choose icons above to add them to the pack.</p>)}
        <IconContainer icons={selectedIcons(icons, iconSel)} selected={iconSel} filter={iconFilter} clampHeight={clampAxis === "height" ? clampValue : undefined} clampWidth={clampAxis === "width" ? clampValue : undefined} iconChange={handleIconSelectedChange} />
        {iconSel.length > 0 && moduleId && moduleId.length > 0 && (<>
            <Suspense fallback={(<p>Loading...</p>)}>
                <CodeBox language={getGeneratedLanguage(genType)} gen={genAsync} />
            </Suspense>
        </>)}
    </>)


}

const IconContainer = (prop) => {
    if (prop.icons.length === 0) return null;
    return (<div className="iconGrid">
        {prop.icons.map((icon) => (
            <IconBox key={icon.key} clampHeight={prop.clampHeight} clampWidth={prop.clampWidth} icon={icon} checked={prop.selected.indexOf(icon.index) >= 0} onChange={(evt) => { prop.iconChange(icon, evt); }} />
        ))}
    </div>);
}
const CodeBox = (prop) => (<GeneratedCode language={prop.language} {...prop.gen.read()} />);

export default IconPackGenerator;
