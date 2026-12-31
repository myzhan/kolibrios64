"""Compile the twelve original Tiny BASIC 1.0.4 translation units for K64."""
from pathlib import Path
import argparse
import json
import os
import re
import shutil
import sys
import tempfile

here = Path(__file__).resolve().parent
sys.path.insert(0, str(here.parents[1] / 'tools'))
from native_fasm import compile_c, fasm_source

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--check', action='store_true')
parser.add_argument('--upstream', type=Path, help='verify inputs against a KolibriOS tree')
parser.add_argument('--clang', default=os.getenv('CLANG', 'clang'))
args = parser.parse_args()

# Compile the SDK response file's translation units. Local adaptations only
# affect the temporary host build, never the sources shipped to guest KTCC.
lines = (here/'build.txt').read_text().splitlines()
prefix = '/kolibrios/develop/tinybasic/'
sources = [here/line[len(prefix):] for line in lines if line.startswith(prefix+'src/')]
if len(sources)!=12 or set(sources)!=set((here/'src').glob('*.c')):
    raise SystemExit('Update build.txt to include each original C translation unit once')
if args.upstream:
    stock = args.upstream/'programs/develop/tinybasic-1.0.4'
    for source in sources + sorted((here/'inc').glob('*.h')):
        if source.read_bytes() != (stock/source.relative_to(here)).read_bytes():
            raise SystemExit('Original input mismatch: '+str(source))
compat = (here / 'compat.h').read_text()
for fn in re.findall(r'\btb_(\w+)\(', compat):
    compat += f'\n#define {fn} tb_{fn}'


def adapt(path):
    code = path.read_text()
    if path.stem == 'tinybasic':
        # Keep the installed native backend independent of the external compiler.
        code = code[:code.index('static void output_exe')] + (here / 'native.h').read_text() + code[code.index('int main ('):]
        code = code[:code.index('    case OUTPUT_EXE:')] + '''    case OUTPUT_EXE:
      output_native (program);
      break;
  }

''' + code[code.index('  /* clean up and return success */'):]
        code = code.replace('exit(0);', 'exit(code);')
        code = code.replace('if (! strcmp ("lst", option))', 'if (!*option || ! strcmp ("lst", option))')
    if path.stem == 'interpret':
        # The original division path omitted the one signed overflow
        # possible for two int16 operands. Match -Oexe and -Oc here.
        code = code.replace('result_store /= divisor;', """{
            result_store /= divisor;
            if (result_store > 32767)
              this->priv->errors->set_code
                (this->priv->errors, E_OVERFLOW, 0, this->priv->line->label);
          }""")
    if path.stem == 'generatec':
        code = code.replace('declaration[60]', 'declaration[80]')
        # Keep upstream statement generation. Dispatch by program counter
        # instead of C recursion and check each intermediate BASIC value.
        code = code.replace('strlen (factor_text) + 2);\n    sprintf (factor_buffer, "-%s"',
                            'strlen (factor_text) + 13);\n    sprintf (factor_buffer, "bas_check(-%s)"')
        for left, right in [('term_text', 'factor_text'), ('expression_text', 'term_text')]:
            at = code.index(f'        {left} = realloc ({left},')
            end = code.index(f'        free ({right});', at)
            code = code[:at] + f"""        char *result = malloc (strlen ({left}) + strlen ({right}) + 16);
        sprintf (result, "bas_op(%s,'%c',%s)", {left}, operator_char, {right});
        free ({left});
        {left} = result;
""" + code[end:]
        code = code.replace('label=%s; goto goto_block;', 'bas_pc=bas_target(%s);')
        code = code.replace('return_text = malloc (8);', 'return_text = malloc (16);')
        code = code.replace('strcpy (return_text, "return;");', 'strcpy (return_text, "bas_return();");')
        code = code.replace('var_text = malloc (18);', 'var_text = malloc (24);')
        code = code.replace('"%s%c = bas_input();",', '"%s%c = bas_input(%d);",')
        code = code.replace("variable->variable + 'a' - 1);", "variable->variable + 'a' - 1, variable == inputn->first);")
        code = code.replace('if (! statement)', 'if (!statement || statement->class == STATEMENT_NONE)')
        # Generate the runtime from real C source, preserving quotes and
        # backslashes in the text embedded in the compiler image.
        runtime = json.dumps((here/'translated.c').read_text())
        dispatch = (here/'dispatch.h').read_text().replace('/* TRANSLATED_RUNTIME */', runtime)
        code = (code[:code.index('static void generate_line (')]
                + code[code.index('static void generate_variables ('):code.index('static void generate_bas_input (')]
                + dispatch + code[code.index('static void destroy ('):])
        # Literal percent and backslash characters must survive C printf.
        at = code.index('case OUTPUT_STRING:', code.index('static char *output_print'))
        end = code.index('case OUTPUT_EXPRESSION:', at)
        code = code[:at] + '''case OUTPUT_STRING:
          tb_escape (&format_text, output->output.string);
          break;
        ''' + code[end:]
    return code


def localize(asm, unit):
    # Scope internal symbols exactly as separate object files would. Many
    # upstream units use static variables named 'this' and 'data'.
    globals_ = set(re.findall(r'^\s*\.globl\s+(\w+)', asm, re.M))
    labels = set(re.findall(r'^([a-zA-Z_]\w*(?:\.\w+)*):', asm, re.M))
    labels.update(re.findall(r'^\s*\.comm\s+([\w.]+)', asm, re.M))
    private = labels - globals_
    def rewrite(line):
        if line.lstrip().startswith(('.asciz', '.ascii', '.file')):
            return line
        def symbol(m):
            name = m[0]
            if name.startswith('.L') or name in private:
                return 'tb_' + unit + '_' + name.replace('.', '_')
            return name
        return re.sub(r'(?<![\w.])\.?[a-zA-Z_]\w*(?:\.\w+)*', symbol, line)
    return '\n'.join(rewrite(line) for line in asm.splitlines()) + '\n'


with tempfile.TemporaryDirectory() as tmp:
    folder = Path(tmp)
    for header in ('ctype.h', 'stdlib.h', 'stdio.h', 'string.h'):
        (folder / header).write_text('#include "compat.h"\n')
    (folder / 'compat.h').write_text(compat+'\n')
    modules = []
    for unit in sorted(sources):
        path = folder / unit.name
        path.write_text(adapt(unit))
        asm = compile_c(path, args.clang, extra_flags=(
            '-I', str(folder), '-I', str(here / 'inc'), '-include', 'compat.h', '-fwrapv'))
        modules.append(localize(asm, unit.stem))
    runtime = Path(shutil.copy(here / 'runtime.c', folder))
    asm = compile_c(runtime, args.clang, extra_flags=(
        '-I', str(here.parent / 'common'), '-fwrapv'))
    modules.append(localize(asm, 'runtime'))
    core = fasm_source(''.join(modules),'tb','0x100600000',initialized_data=True)
    result = ('; Tiny BASIC 1.0.4, Damian Gareth Walker, 2019. Generated by generate.py.\n' +
              core.replace('end virtual','assert $ <= 0x1007ef000\nend virtual'))
    target = here/'core.inc'
    if args.check:
        if target.read_text()!=result:
            raise SystemExit('Regenerate '+str(target))
    else:
        target.write_text(result)
