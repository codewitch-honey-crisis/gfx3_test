#!/usr/bin/env python3
"""Lists what's public in gfx (or in uix) and has no doc comment, or one that's missing a parameter, a
return value or an enum's value, or that names a parameter there isn't. It needs doxygen.

    python3 tests/doc_lint.py [gfx or uix]

It gives 1 if there's anything to list. Whatever is in helpers, between @cond and @endcond, or
private is left out, as are destructors and default constructors that are only protected."""
import glob, os, re, subprocess, sys, tempfile
import xml.etree.ElementTree as ET

root = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', sys.argv[1] if len(sys.argv) > 1 else 'gfx', 'src')
settings = f'''INPUT="{root}"
FILE_PATTERNS=*.hpp
GENERATE_HTML=NO
GENERATE_LATEX=NO
GENERATE_XML=YES
QUIET=YES
WARNINGS=NO
EXTRACT_ALL=YES
INHERIT_DOCS=NO
MACRO_EXPANSION=YES
EXPAND_ONLY_PREDEF=YES
PREDEFINED=GFX_FORCE_INLINE=inline GFX_NOINLINE= GFX_TABLE_CONSTEXPR=constexpr "GFX_STROKE_CLIP_RESULT(x)=gfx_result" "GFX_STROKE_XF_RESULT(x,y)=gfx_result" "GFX_FAST_CLIP_RESULT(x)=gfx_result" GFX_HAS_PROGMEM
'''


def text(e):
    return ''.join(e.itertext()).strip() if e is not None else ''


def main():
    found = set()
    with tempfile.TemporaryDirectory() as out:
        subprocess.run(['doxygen', '-'], input=settings + f'OUTPUT_DIRECTORY="{out}"\n', text=True, check=True, stderr=subprocess.DEVNULL)
        compounds = [c for f in glob.glob(out + '/xml/*.xml') for c in ET.parse(f).getroot().iter('compounddef')]
    private = {text(c.find('compoundname')) for c in compounds if c.get('prot') == 'private'}
    for c in compounds:
        name = text(c.find('compoundname'))
        parts = name.split('::')
        if 'helpers' in name or '@' in name or c.get('kind') in ('file', 'dir', 'page') or any('::'.join(parts[:i + 1]) in private for i in range(len(parts))):
            continue
        at = c.find('location')
        if c.get('kind') in ('class', 'struct', 'union') and not text(c.find('briefdescription')):
            found.add((os.path.basename(at.get('file')), int(at.get('line')), name, 'brief'))
        for m in c.iter('memberdef'):
            what, prot = text(m.find('name')), m.get('prot')
            if prot == 'private' or m.get('kind') == 'friend' or '@' in what:
                continue
            params = [text(p.find('declname')) for p in m.findall('param')]
            if prot == 'protected' and not params and what.lstrip('~') == parts[-1]:
                continue
            missing = [] if text(m.find('briefdescription')) else ['brief']
            details = m.find('detaileddescription')
            if m.get('kind') == 'function':
                named = {text(p) for p in details.iter('parametername')}
                missing += ['param ' + p for p in params if p and p not in named]
                types = [text(p.find('declname')) or text(p.find('type')).split()[-1] for t in m.findall('templateparamlist') for p in t]
                missing += ['no such param ' + p for p in sorted(named) if p not in params and p not in types]
                gives = re.sub(r'\b(constexpr|static|inline|virtual|explicit|friend)\b', '', text(m.find('type'))).strip()
                # (what gives *this says so in its brief)
                if gives and gives != 'void' and not gives.endswith('&') and not any(s.get('kind') == 'return' for s in details.iter('simplesect')):
                    missing.append('return')
            missing += ['value ' + text(v.find('name')) for v in m.findall('enumvalue') if not text(v.find('briefdescription'))]
            if missing:
                at = m.find('location')
                found.add((os.path.basename(at.get('file')), int(at.get('line')), name + '::' + what, ', '.join(missing)))
    for f in sorted(found):
        print('%s:%d: %s: %s' % f)
    print(len(found), 'to document')
    return 1 if found else 0


sys.exit(main())
