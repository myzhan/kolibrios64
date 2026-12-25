# TinyPy itself compiles this module. Keep modules in the VM cache. Never
# assume that a source directory is writable or reuse stale .tpc files.
import py2bc

# Match the module dictionary provided by py2bc._import for 'from ...'
# assignments, including in __main__. Keep compilation entirely in memory.
def import_file(fname, name):
    g = {'__name__': name}
    g['__dict__'] = g
    MODULES[name] = g
    code = py2bc._compile(load(fname), fname)
    g['__code__'] = code
    exec(code, g)
    return g

py2bc.import_fname = import_file

def import_source(name):
    if name == 'pygame.locals' and 'pygame' in MODULES:
        return MODULES['pygame']['locals']
    if name in MODULES:
        return MODULES[name]
    path = script_dir + name + '.py'
    if not exists(path):
        path = name + '.py'
    return py2bc.import_fname(path, name)

BUILTINS['import'] = import_source

# The original std_modules/file/fs.c issues int 0x40. Recreate its file
# objects over the VM's native load/save builtins with binary-safe strings.
class File:
    def __init__(self, name, mode):
        self.name = name
        self.mode = mode
        self.pos = 0
        self.closed = 0
        if mode == 'w' or mode == 'wb':
            save(name, '')
        elif mode == 'a' or mode == 'ab':
            if not exists(name):
                save(name, '')
            self.pos = len(load(name))
        elif mode != 'r' and mode != 'rb':
            raise 'IOError: invalid file mode'
        self.size = len(load(name))
    def close(self):
        self.closed = 1
    def read(self, n=-1):
        if self.closed or self.mode[0] != 'r':
            raise 'IOError: file not open for reading'
        text = load(self.name)
        if n < 0:
            n = len(text)
        part = text[self.pos:self.pos+n]
        self.pos += len(part)
        return part
    def write(self, text):
        if self.closed or self.mode[0] == 'r':
            raise 'IOError: file not open for writing'
        data = load(self.name)
        save(self.name, data + text)
        self.size = len(data) + len(text)
        self.pos = self.size
        return len(text)

def open_file(name, mode='r'):
    return File(name, mode)
MODULES['file'] = {'open':open_file}

# Public bitwise API uses unsigned 32-bit values even on a 64-bit host.
def bit_add(x, y):
    return (x | y) & 4294967295

def bit_mul(x, y):
    return (x & y) & 4294967295

MODULES['bitwise'] = {'__name__':'bitwise', 'add':bit_add, 'mul':bit_mul}

# The bundled tokenizer treats the 'e' of 1e-4 as a hex digit and
# parses the sign as subtraction. Keep its hex and integer handling.
import tokenize
original_number = tokenize.do_number
def scan_number(s, i, limit):
    if s[i:i+2] == '0x':
        return original_number(s, i, limit)
    j = i
    while j < limit and s[j] >= '0' and s[j] <= '9':
        j += 1
    if j < limit and s[j] == '.':
        j += 1
        while j < limit and s[j] >= '0' and s[j] <= '9':
            j += 1
    if j == limit or s[j] not in ('e','E'):
        return original_number(s, i, limit)
    j += 1
    if j < limit and s[j] in ('+','-'):
        j += 1
    digits = j
    while j < limit and s[j] >= '0' and s[j] <= '9':
        j += 1
    if j == digits:
        raise 'invalid exponent'
    tokenize.T.add('number', s[i:j])
    return j
tokenize.do_number = scan_number

# The stock encoder uses mod.val ('.' on an attribute node) as the
# import name. pygame already contains locals, so bind its parent module.
import encode
def pygame_module(node):
    return node.type == 'get' and node.val == '.' and node.items[0].val == 'pygame' and node.items[1].val == 'locals'

def encode_import(tree):
    for i in range(len(tree.items)):
        if pygame_module(tree.items[i]):
            tree.items[i] = tree.items[i].items[0]
    encode.do_import(tree)

def encode_from(tree):
    if pygame_module(tree.items[0]):
        tree.items[0].val = 'pygame.locals'
    encode.do_from(tree)

encode.fmap['import'] = encode_import
encode.fmap['from'] = encode_from
