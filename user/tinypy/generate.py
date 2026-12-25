#!/usr/bin/env python3
"""Build the original TinyPy VM with the four upstream compiler bytecode modules."""
import argparse
import json
from pathlib import Path
import re
import sys
import tempfile

app = Path(__file__).resolve().parent
root = app.parents[1]
sys.path.insert(0, str(root/'tools'))
from extensions import random_module, regex_module
from native_fasm import compile_c, fasm_source


def adapt(vm):
    def replace(start, stop, body):
        nonlocal vm
        a = vm.index(start)
        vm = vm[:a] + body + '\n' + vm[vm.index(stop, a):]
    replace('#include <setjmp.h>', '#ifdef __GNUC__', '#include "bc.c"')
    replace('tp_obj tp_system(TP) {', 'tp_obj tp_istype(TP) {', '#include "io.c"')
    replace('tp_obj tp_save(TP) {', 'tp_obj tp_fpack(TP) {', '')
    replace('tp_obj tp_exists(TP) {', 'int _tp_lookup_(', '')
    replace('        if ((fabs(v)-fabs((long)v))', '    } else if(type == TP_DICT)',
            '        return format_number(tp,v);')
    replace('    qsort(self.list.val->items,', '    return tp_None;', """    tp_obj *items=self.list.val->items;
    int n=self.list.val->len;
    for (int gap=n/2;gap;gap/=2) for (int i=gap;i<n;i++) {
        tp_obj x=items[i];
        int j=i;
        for (;j>=gap && tp_cmp(tp,items[j-gap],x)>0;j-=gap) items[j]=items[j-gap];
        items[j]=x;
    }""")
    vm = vm.replace('void *codes, int len','const void *codes, int len')
    vm = vm.replace('{"system",tp_system}', '{"raw_input",read_line}')
    vm = vm.replace('0x%x>', '0x%p>')
    vm = vm.replace("if (strchr(s,'.'))", """const char *digits=s+(*s=='-' || *s=='+');
        if (strchr(s,'.') || (!ord && !(digits[0]=='0' && (digits[1]=='x' || digits[1]=='X'))
            && (strchr(s,'e') || strchr(s,'E'))))""")
    # Negative integer literals pass through number() in the Python encoder.
    # Converting unsigned -1 to a double first would round it up to 2**64.
    vm = vm.replace('tp_number(strtoul(s,0,ord))',
                    "tp_number(*s=='-' ? -(double)strtoul(s+1,0,ord) : (double)strtoul(s,0,ord))")
    # A copied list owns only len slots, not the source's spare capacity.
    vm = vm.replace('*r = *o; r->gci = 0;\n    r->items = (tp_obj*)',
                    '*r = *o; r->gci = 0; r->alloc=o->len;\n    r->items = (tp_obj*)')
    vm = vm.replace('if (k >= self->len)', 'if (k < 0 || k >= self->len)')
    vm = vm.replace('_tp_list_set(tp,self.list.val,k.number.val,v,',
                    'int i=k.number.val; if (i<0) i+=self.list.val->len; _tp_list_set(tp,self.list.val,i,v,')
    vm = vm.replace('b = _tp_min(l,(b<0?l+b:b));',
                    'a=_tp_min(a,l); b=_tp_max(a,_tp_min(l,(b<0?l+b:b)));')
    vm = vm.replace('tp_obj r = tp_string_t(tp,al*n);',
                    'if (al && n>0x7fffffff/al) memory_error(); tp_obj r = tp_string_t(tp,al*n);')
    vm = vm.replace('exit(-1);','exit(1);')
    vm = vm.replace('vsprintf(s,fmt,arg);', 'vsnprintf(s,l+1,fmt,arg);')
    # Bytecode is made of 4-byte slots, including the two slots per double.
    vm = vm.replace('RA = tp_number(*(tp_num*)(*++cur).string.val);',
                    '{tp_num value; ++cur; memcpy(&value,cur,sizeof value); RA = tp_number(value);}')
    vm = vm.replace('*(tp_num*)r.string.val = v;', 'memcpy((void*)r.string.val,&v,sizeof v);')
    vm = vm.replace('TP_OP(tp_mod,((long)a)%((long)b));', 'TP_OP(tp_mod,modulo(tp,a,b));')
    vm = vm.replace('TP_OP(tp_div,a/b);', 'TP_OP(tp_div,divide(tp,a,b));')
    vm = vm.replace('tp_frame_ f;', 'tp_frame_ f={0};')
    vm = vm.replace('tp_obj code = TP_OBJ();\n    tp_obj globals = TP_OBJ();',
                    'tp_obj code = TP_STR();\n    tp_obj globals = TP_TYPE(TP_DICT);')
    return vm


def build(src, clang):
    with tempfile.TemporaryDirectory(prefix='tinypy64-') as tmp:
        d = Path(tmp)
        vm = (src/'tinypy.c').read_text(encoding='latin1')
        (d/'vm.c').write_text(adapt(vm))
        # Emit bytecode as compact DB rows, without a duplicate writable copy.
        declarations, data = [], []
        for name, body in re.findall(r'unsigned char (\w+)\[\] = \{([^}]+)\}', (src/'bc.c').read_text()):
            code = bytes(map(int, re.findall(r'\d+', body)))
            declarations.append(f'extern const unsigned char {name}[{len(code)}];')
            data.extend(['align 8', name+':'])
            for i in range(0,len(code),32):
                data.append('        db '+','.join(map(str,code[i:i+32])))
        assert len(declarations)==4
        (d/'bc.c').write_text('\n'.join(declarations))
        platform = (app.parent/'ktcc/platform.c').read_text()
        start = platform.index('/* Bucket small allocations')
        end = platform.index('void *realloc(', start)
        platform = platform[:start]+'#include "heap.c"\n'+platform[end:]
        (d/'platform.c').write_text(platform.replace('tcc: internal compiler error','TinyPy: internal error'))
        (d/'main.c').write_text((app/'main.c').read_text())
        (d/'bootstrap.h').write_text('static const char bootstrap[] = '+json.dumps((app/'bootstrap.py').read_text())+';')
        modules = []
        for unit in ('math.c','init.c'):
            code = (src.parent/'std_modules/math'/unit).read_text()
            modules.append(re.sub(r'^#include .+$', '', code, flags=re.M))
        modules = '\n'.join(modules)
        # Freestanding math uses IEEE results, not the host C library's errno.
        modules = modules.replace('errno == EDOM || errno == ERANGE', '!__builtin_isfinite(r)')
        modules = modules.replace('num = log10(x);', 'num = r = log10(x);')
        modules = modules.replace('den = log10(y);', 'den = r = log10(y); if (!den) goto excep;')
        modules = modules.replace('"%s(x): x=%f ', '"%s(x): ').replace('"%s(x, y): x=%f,y=%f ', '"%s(x, y): ')
        modules += '\n'+random_module(src.parent/'std_modules/random')
        modules += '\n'+regex_module(src.parent/'std_modules/re')
        (d/'modules.h').write_text(modules)
        pygame = (src.parent/'std_modules/pygame/init.c').read_text()
        (d/'pygame-init.h').write_text(pygame[pygame.index('#define PYGAME_LOCALS'):])
        asm = compile_c(d/'main.c',clang,extra_flags=(
            '-I'+str(app),'-I'+str(app.parent/'ktcc'),'-std=gnu11',
            '-fno-strict-aliasing','-fwrapv','-fvisibility=hidden'))
        return fasm_source(asm,'pyt','tool_bss',initialized_data=True)+'\n'.join(data)+'\n'


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source', type=Path, default=root.parent/'kolibrios')
    parser.add_argument('--clang', default='clang')
    args = parser.parse_args()
    content = build(args.source/'programs/develop/tinypy/tinypy',args.clang)
    (app/'core.inc').write_text(content)
