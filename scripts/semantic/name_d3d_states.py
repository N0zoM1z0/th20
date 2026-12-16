"""Write Direct3D 9 render, sampler and texture-stage states with SDK names.
usage: scripts/repo-python scripts/semantic/name_d3d_states.py [--check]

Names come from the pinned SDK's d3d9types.h. In src/, the state argument of
SetRenderState, SetSamplerState, SetTextureStageState and the D3D_SET_RENDER /
D3D_SET_SAMPLER macros (`static_cast<D3DRENDERSTATETYPE>(0x7)` or a bare
number) becomes its D3DRS_/D3DSAMP_/D3DTSS_ name, and a literal value becomes
the name of that state's value type (D3DBLEND_, D3DCMP_, D3DTOP_, D3DTA_,
D3DTEXF_, D3DTADDRESS_, D3DCULL_, D3DFILL_, D3DSHADE_, D3DFOG_, D3DZB_,
D3DMCS_, TRUE/FALSE). SetFVF(N) becomes its D3DFVF_ flags. The values are
the same constants, so the generated code does not change. --check lists the
calls that still use numbers and fails if there are any. Without the SDK
(public CI), --check only fails on numeric state arguments and SetFVF
formats, which needs no header."""
import re, sys
from pathlib import Path

HEADER = next(Path('.tools/msvc').rglob('d3d9types.h'), None)
if HEADER is None:
    if '--check' not in sys.argv[1:]:
        sys.exit('error: d3d9types.h not found under .tools/msvc')
    NUMBER = r'(?:0[xX][0-9A-Fa-f]+|\d+)[uUlL]*'
    BARE = re.compile(r'\b(?:SetRenderState|D3D_SET_RENDER|D3D_SET_SAMPLER)\s*\(\s*(?:static_cast<[^>]*>\s*\(\s*)?' + NUMBER +
                      r'|\b(?:SetSamplerState|SetTextureStageState)\s*\(\s*[^,()]+,\s*(?:static_cast<[^>]*>\s*\(\s*)?' + NUMBER +
                      r'|\bSetFVF\s*\(\s*' + NUMBER)
    left = 0
    for path in sorted(Path('src').iterdir()):
        if path.suffix in ('.cpp', '.hpp', '.inc') and BARE.search(path.read_text()):
            print(f'{path}: Direct3D states written as numbers')
            left += 1
    print(f'Direct3D state check (without SDK values): {left} unnamed')
    sys.exit(1 if left else 0)
text = HEADER.read_text(errors='replace')
text = re.sub(r'/\*.*?\*/|//[^\n]*', '', text, flags=re.S)


def enum_values(prefix):
    values, current = {}, -1
    for body in re.findall(r'typedef enum _?\w*\s*\{(.*?)\}', text, re.S):
        if prefix not in body:
            continue
        current = -1
        for item in body.split(','):
            m = re.match(r'\s*(\w+)\s*(?:=\s*([^,]+))?\s*$', item)
            if not m:
                continue
            name, expr = m.groups()
            if expr is not None:
                expr = expr.strip()
                if re.fullmatch(r'(0[xX][0-9A-Fa-f]+|\d+)[uUlL]*', expr):
                    current = int(expr.rstrip('uUlL'), 0)
                elif expr in values:
                    current = values[expr]
                else:
                    continue
            else:
                current += 1
            if name.startswith(prefix) and not name.endswith('_FORCE_DWORD'):
                values.setdefault(name, current)
    return {v: k for k, v in sorted(values.items(), key=lambda x: x[0], reverse=True)}


def defines(prefix):
    found = {}
    for name, value in re.findall(r'#define\s+(%s\w+)\s+\(?\s*(0[xX][0-9A-Fa-f]+|\d+)[uUlL]*\s*\)?\s*$' % prefix,
                                  text, re.M):
        found[name] = int(value, 0)
    return found


RS, SAMP, TSS = enum_values('D3DRS_'), enum_values('D3DSAMP_'), enum_values('D3DTSS_')
VALUE_ENUMS = {p: enum_values(p) for p in ('D3DBLEND_', 'D3DBLENDOP_', 'D3DCMP_', 'D3DTOP_', 'D3DTEXF_',
                                           'D3DTADDRESS_', 'D3DCULL_', 'D3DFILL_', 'D3DSHADE_', 'D3DFOG_',
                                           'D3DZB_', 'D3DMCS_', 'D3DTTFF_')}
TA = defines('D3DTA_')
FVF = defines('D3DFVF_')
BOOLEAN = {'ZWRITEENABLE', 'ALPHATESTENABLE', 'LASTPIXEL', 'DITHERENABLE', 'ALPHABLENDENABLE', 'FOGENABLE',
           'SPECULARENABLE', 'STENCILENABLE', 'CLIPPING', 'LIGHTING', 'COLORVERTEX', 'LOCALVIEWER',
           'NORMALIZENORMALS', 'POINTSPRITEENABLE', 'POINTSCALEENABLE', 'MULTISAMPLEANTIALIAS',
           'SCISSORTESTENABLE', 'SEPARATEALPHABLENDENABLE', 'RANGEFOGENABLE', 'ANTIALIASEDLINEENABLE',
           'TWOSIDEDSTENCILMODE', 'SRGBWRITEENABLE', 'INDEXEDVERTEXBLENDENABLE'}


def value_name(state, value):
    """The SDK name of a literal value for STATE, or None."""
    short = state.split('_', 1)[1]
    def pick(prefix):
        return VALUE_ENUMS[prefix].get(value)
    if state.startswith('D3DRS_'):
        if short in BOOLEAN:
            return 'TRUE' if value == 1 else 'FALSE' if value == 0 else None
        if short in ('SRCBLEND', 'DESTBLEND', 'SRCBLENDALPHA', 'DESTBLENDALPHA'):
            return pick('D3DBLEND_')
        if short in ('BLENDOP', 'BLENDOPALPHA'):
            return pick('D3DBLENDOP_')
        if short in ('ZFUNC', 'ALPHAFUNC', 'STENCILFUNC'):
            return pick('D3DCMP_')
        if short == 'CULLMODE':
            return pick('D3DCULL_')
        if short == 'FILLMODE':
            return pick('D3DFILL_')
        if short == 'SHADEMODE':
            return pick('D3DSHADE_')
        if short in ('FOGTABLEMODE', 'FOGVERTEXMODE'):
            return pick('D3DFOG_')
        if short == 'ZENABLE':
            return pick('D3DZB_')
        if short.endswith('MATERIALSOURCE'):
            return pick('D3DMCS_')
        return None
    if state.startswith('D3DTSS_'):
        if short in ('COLOROP', 'ALPHAOP'):
            return pick('D3DTOP_')
        if short.endswith('ARG0') or short.endswith('ARG1') or short.endswith('ARG2') or short == 'RESULTARG':
            selector = {v: k for k, v in TA.items() if k not in ('D3DTA_SELECTMASK',) and v < 0x10}
            modifiers = {v: k for k, v in TA.items() if v >= 0x10 and k != 'D3DTA_SELECTMASK'}
            base = selector.get(value & 0xf)
            rest = value & ~0xf
            if base is None:
                return None
            names = [base]
            for bit, name in sorted(modifiers.items()):
                if rest & bit:
                    names.append(name)
                    rest &= ~bit
            return None if rest else ' | '.join(names)
        if short == 'TEXTURETRANSFORMFLAGS':
            return pick('D3DTTFF_')
        return None
    if state.startswith('D3DSAMP_'):
        if short.startswith('ADDRESS'):
            return pick('D3DTADDRESS_')
        if short.endswith('FILTER'):
            return pick('D3DTEXF_')
    return None


def fvf_name(value):
    position = {v: k for k, v in FVF.items() if k in ('D3DFVF_XYZ', 'D3DFVF_XYZRHW', 'D3DFVF_XYZW') or
                re.fullmatch(r'D3DFVF_XYZB\d', k)}
    parts, rest = [], value
    pos = value & FVF['D3DFVF_POSITION_MASK']
    if pos:
        if pos not in position:
            return None
        parts.append(position[pos])
        rest &= ~FVF['D3DFVF_POSITION_MASK']
    for name in ('D3DFVF_NORMAL', 'D3DFVF_PSIZE', 'D3DFVF_DIFFUSE', 'D3DFVF_SPECULAR'):
        if rest & FVF[name]:
            parts.append(name)
            rest &= ~FVF[name]
    count = (rest & FVF['D3DFVF_TEXCOUNT_MASK']) >> FVF['D3DFVF_TEXCOUNT_SHIFT']
    if count:
        parts.append(f'D3DFVF_TEX{count}')
        rest &= ~FVF['D3DFVF_TEXCOUNT_MASK']
    return None if rest or not parts else ' | '.join(parts)


NUMBER = r'(0[xX][0-9A-Fa-f]+|\d+)[uUlL]*'
STATE_ARG = r'(?:static_cast<\s*(D3D\w+TYPE)\s*>\s*\(\s*' + NUMBER + r'\s*\)|' + NUMBER + r'|(D3D(?:RS|SAMP|TSS)_\w+))'
CALLS = [
    ('SetRenderState', re.compile(r'(SetRenderState\s*\(\s*)' + STATE_ARG + r'(\s*,\s*)([^,()]+?)(\s*\))'), RS, 'D3DRS_'),
    ('D3D_SET_RENDER', re.compile(r'(D3D_SET_RENDER\s*\(\s*)' + STATE_ARG + r'(\s*,\s*)([^,()]+?)(\s*\))'), RS, 'D3DRS_'),
    ('SetSamplerState', re.compile(r'(SetSamplerState\s*\(\s*[^,()]+,\s*)' + STATE_ARG + r'(\s*,\s*)([^,()]+?)(\s*\))'),
     SAMP, 'D3DSAMP_'),
    ('D3D_SET_SAMPLER', re.compile(r'(D3D_SET_SAMPLER\s*\(\s*)' + STATE_ARG + r'(\s*,\s*)([^,()]+?)(\s*\))'),
     SAMP, 'D3DSAMP_'),
    ('SetTextureStageState', re.compile(r'(SetTextureStageState\s*\(\s*[^,()]+,\s*)' + STATE_ARG +
                                        r'(\s*,\s*)([^,()]+?)(\s*\))'), TSS, 'D3DTSS_'),
]
FVF_CALL = re.compile(r'(SetFVF\s*\(\s*)' + NUMBER + r'(\s*\))')

check = '--check' in sys.argv[1:]
left = 0
for path in sorted(Path('src').iterdir()):
    if path.suffix not in ('.cpp', '.hpp', '.inc'):
        continue
    source = path.read_text()
    new = source
    for label, pattern, names, prefix in CALLS:
        def rewrite(m, names=names):
            global left
            cast_value, plain, named = m.group(3), m.group(4), m.group(5)
            state = named or names.get(int(cast_value or plain, 0))
            if state is None:
                left += 1
                return m.group(0)
            value = m.group(7).strip()
            literal = re.fullmatch(NUMBER, value)
            if literal:
                spelled = value_name(state, int(literal.group(1), 0))
                if spelled is not None:
                    value = spelled
            return f'{m.group(1)}{state}{m.group(6)}{value}{m.group(8)}'
        new = pattern.sub(rewrite, new)

    def rewrite_fvf(m):
        global left
        spelled = fvf_name(int(m.group(2), 0))
        if spelled is None:
            left += 1
            return m.group(0)
        return m.group(1) + spelled + m.group(3)
    new = FVF_CALL.sub(rewrite_fvf, new)
    if new != source:
        if check:
            print(f'{path}: Direct3D states written as numbers')
            left += 1
        else:
            path.write_text(new)
print(f'Direct3D state check: {left} unnamed' if check else f'{left} states left unnamed')
sys.exit(1 if check and left else 0)
