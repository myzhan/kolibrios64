// Exercise the translated exporter with sparse PCI functions and malformed replies.
#include <cassert>
#include <cstring>
using byte = unsigned char;
using word = unsigned short;
using dword = unsigned;
using addr = unsigned long;
static long cmm_call(long, long, addr, long, long);
static int cmm_file_op(long, addr, addr, dword);
#include "acpi-export.inc"

enum Mode { Normal, Empty, Failed, Repeated, WrongBdf, Oversize, Unwritable };
static Mode mode;
static int writes;

static long cmm_call(long op, long sub, addr buf, long cursor, long arg) {
    assert(op == 13 && sub == SYSTEM_PCI_RESOURCES && !arg);
    auto &row = *reinterpret_cast<Resource *>(buf);
    row = {};
    row.count = 1;
    row.pin = 1;
    row.flags = PCI_FUNC_GSI;
    if (!cursor) {
        if (mode == Empty) return 0;
        row.bdf = 0x19;
        row.id = 0x12348086;
        row.gsi = 32;
    } else if (cursor == 0x1a) {
        if (mode == Failed) return -1;
        if (mode == Repeated) return cursor;
        if (mode == WrongBdf) return cursor+2;
        if (mode == Oversize) row.count = 9;
        row.bdf = 0x102;
        row.pin = 0;
    } else if (cursor == 0x103) {
        row.bdf = 0x205;
        row.flags = 0;
    } else {
        assert(cursor == 0x206);
        row.bdf = 0xffff;
        row.id = 0xabcdef01;
        row.gsi = 300;
    }
    return row.bdf+1;
}

static int cmm_file_op(long op, addr path, addr data, dword size) {
    const dword expected[] = {0x19,0x12348086,32,0,0xffff,0xabcdef01,300,0,0xffffffff};
    assert(!op && !strcmp((const char *)path, "/SYS/DRIVERS/DEVICES.DAT"));
    assert(size == sizeof(expected) && !memcmp((void *)data, expected, size));
    ++writes;
    return mode == Unwritable;
}

int main() {
    DevInfo table[5];
    const int results[] = {2,0,-1,-1,-1,-1,-2};
    for (int i = Normal; i <= Unwritable; ++i) {
        mode = Mode(i);
        writes = 0;
        memset(table, 0x55, sizeof(table));
        assert(write_device_dat(table) == results[i]);
        assert(writes == (mode == Normal || mode == Unwritable));
    }
}
