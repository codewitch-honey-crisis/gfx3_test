import { scaleIcon } from "./Icons";
const IconBox = (prop) => {
    const cw = prop.clampWidth;
    const ch = !cw && !prop.clampHeight ? 32 : prop.clampHeight;
    const dim = scaleIcon(prop.icon, cw, ch);
    return (<label className="iconBox">
        <input type="checkbox" checked={prop.checked} onChange={prop.onChange} />
        <span dangerouslySetInnerHTML={{ __html: prop.icon.svg }} style={{ width: `${dim.width}px`, height: `${dim.height}px` }}></span>
        <span>{prop.icon.label}</span>
    </label>);
}
export default IconBox;
