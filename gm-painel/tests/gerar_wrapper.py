"""Generate ABI-checked forwarding overrides from the installed MinGW header.

Does not patch the game. Define RF_GM_CUSTOM_MethodName before including
device_forward.inl inside a class deriving IDirect3DDevice9 to supply that
method yourself. Forwarding methods use the member IDirect3DDevice9* real_.
"""
from pathlib import Path
import json
import re

root = Path(__file__).resolve().parents[1]
header = next((root / 'vendor').glob('*/include/d3d9.h'))
source = header.read_text(encoding='utf-8')
block = source.split('DECLARE_INTERFACE_IID_(IDirect3DDevice9,',1)[1].split('};',1)[0]
pattern = re.compile(r'STDMETHOD(?:_\(\s*([^,]+),\s*(\w+)\s*\)|\(\s*(\w+)\s*\))\s*\((.*?)\)\s*PURE;',re.S)
methods=[]
for match in pattern.finditer(block):
    return_type, name_typed, name_hresult, args = match.groups()
    return_type = return_type.strip() if return_type else 'HRESULT'
    name = name_typed or name_hresult
    args = re.sub(r'^\s*THIS_?\s*', '', args).strip()
    declarations=[]; names=[]
    for i,arg in enumerate(args.split(',') if args else []):
        arg = ' '.join(arg.strip().split())
        ending = re.search(r'(\w+)\s*$',arg)
        # Header contains a few unnamed primitive/pointer parameters.
        if not ending or (' ' not in arg and '*' not in arg and '&' not in arg):
            arg_name=f'arg{i}'
            arg += ' '+arg_name
        else:
            arg_name=ending.group(1)
        declarations.append(arg);names.append(arg_name)
    methods.append(dict(slot=len(methods),return_type=return_type,name=name,
                        declarations=declarations,argument_names=names))

assert len(methods)==119, f'Expected 119 methods; found {len(methods)}'
assert methods[17]['name']=='Present' and methods[42]['name']=='EndScene'
lines=['// Generated from the vendored d3d9.h; do not edit by hand.',
       '// Include INSIDE a public class deriving IDirect3DDevice9.',
       '// Requires member IDirect3DDevice9* real_.',
       '// Define RF_GM_CUSTOM_<MethodName> to omit a forwarding override.',
       '// No include guard: deliberately usable in more than one wrapper class.','']
for method in methods:
    name=method['name']
    args=', '.join(method['declarations'])
    call=', '.join(method['argument_names'])
    ret='' if method['return_type']=='void' else 'return '
    lines += [f'// vtable slot {method["slot"]}',f'#ifndef RF_GM_CUSTOM_{name}',
              f'{method["return_type"]} STDMETHODCALLTYPE {name}({args}) noexcept override {{ {ret}real_->{name}({call}); }}',
              '#endif','']
(root/'src'/'device_forward.inl').write_text('\n'.join(lines),encoding='utf-8')
(root/'tests'/'device_methods.json').write_text(json.dumps(methods,indent=2)+'\n',encoding='utf-8')

# Instantiation proves the generated class supplies every pure COM virtual.
# Compile only; no device is created and the game is never opened.
check='''#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <d3d9.h>
#include <type_traits>
class ForwardingCheck final : public IDirect3DDevice9 {
public:
    IDirect3DDevice9* real_ = nullptr;
#include "../src/device_forward.inl"
};
static_assert(!std::is_abstract_v<ForwardingCheck>, "Missing COM override");
static_assert(sizeof(void*) == 4, "Compile with the 32-bit compiler");
ForwardingCheck compileOnlyInstance;
'''
(root/'tests'/'wrapper_compile.cpp').write_text(check,encoding='utf-8')
print('Generated 119 STDMETHODCALLTYPE overrides and compile-only ABI check.')
