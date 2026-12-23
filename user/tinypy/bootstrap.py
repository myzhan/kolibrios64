# TinyPy itself compiles this module. Keep modules in the VM cache. Never
# assume that a source directory is writable or reuse stale .tpc files.
import py2bc
def import_source(name):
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
