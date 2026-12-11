// SPDX-License-Identifier: MPL-2.0
// Uxn stack-machine instruction set.
struct stack { uint8_t data[255]; unsigned depth; };
static struct stack work, return_stack;
static uint8_t *ram;
static uint8_t dev[256];
static int fault, exit_state;
static unsigned cycles_remaining;

static unsigned load16(unsigned addr) {
    return ram[(uint16_t)addr] * 256u + ram[(uint16_t)(addr + 1)];
}

static unsigned port16(unsigned port) {
    return dev[(uint8_t)port] * 256u + dev[(uint8_t)(port + 1)];
}

static void put16(unsigned port, unsigned value) {
    dev[(uint8_t)port] = value >> 8;
    dev[(uint8_t)(port + 1)] = value;
}

static unsigned pull(const struct stack *s, unsigned *depth, unsigned bytes) {
    if (*depth < bytes) { fault = 1; return 0; }
    unsigned value = s->data[--*depth];
    if (bytes == 2) value |= s->data[--*depth] << 8;
    return value;
}

static void stack_push(struct stack *s, unsigned value, unsigned bytes) {
    if (fault) return;
    if (s->depth + bytes > sizeof s->data) { fault = 2; return; }
    if (bytes == 2) s->data[s->depth++] = value >> 8;
    s->data[s->depth++] = value;
}

static unsigned input(unsigned port);
static void output(unsigned port, unsigned value);

static unsigned mem_get(unsigned addr, unsigned bytes, unsigned page) {
    unsigned value = ram[addr];
    if (bytes == 2) value = (value << 8) | ram[(addr + 1) & page];
    return value;
}

static void mem_set(unsigned addr, unsigned value, unsigned bytes, unsigned page) {
    if (fault) return;
    if (bytes == 2) {
        ram[addr] = value >> 8;
        addr = (addr + 1) & page;
    }
    ram[addr] = value;
}

static uint16_t jump(uint16_t pc, unsigned address, unsigned bytes) {
    return bytes == 2 ? address : pc + (int8_t)address;
}

static void evaluate(uint16_t pc) {
    if (!pc || exit_state || fault) return;
    unsigned handler = 0;
    while (cycles_remaining && !exit_state) {
        --cycles_remaining;
        uint16_t location = pc;
        unsigned instruction = ram[pc++];
        unsigned op = instruction & 31, bytes = 1 + ((instruction >> 5) & 1);
        struct stack *s = instruction & 64 ? &return_stack : &work;
        struct stack *other = instruction & 64 ? &work : &return_stack;
        unsigned held = s->depth;
        unsigned *depth = instruction & 128 ? &held : &s->depth;
        unsigned a, b, c;
#define POP(n) pull(s, depth, n)
#define PUSH(v,n) stack_push(s, v, n)
        switch (op) {
        case 0:
            switch (instruction) {
            case 0x00: return;
            case 0x20: case 0x40: case 0x60:
                a = load16(pc);
                pc += 2;
                if (instruction == 0x20 && !POP(1)) break;
                if (instruction == 0x60) stack_push(&return_stack, pc, 2);
                pc += a;
                break;
            default:
                a = mem_get(pc, bytes, 0xffff);
                pc += bytes;
                PUSH(a, bytes);
                break;
            }
            break;
        case 1: a = POP(bytes); PUSH(a + 1, bytes); break;
        case 2: POP(bytes); break;
        case 3: a = POP(bytes); POP(bytes); PUSH(a, bytes); break;
        case 4: a = POP(bytes); b = POP(bytes); PUSH(a, bytes); PUSH(b, bytes); break;
        case 5: a = POP(bytes); b = POP(bytes); c = POP(bytes); PUSH(b, bytes); PUSH(a, bytes); PUSH(c, bytes); break;
        case 6: a = POP(bytes); PUSH(a, bytes); PUSH(a, bytes); break;
        case 7: a = POP(bytes); b = POP(bytes); PUSH(b, bytes); PUSH(a, bytes); PUSH(b, bytes); break;
        case 8: a = POP(bytes); b = POP(bytes); PUSH(b == a, 1); break;
        case 9: a = POP(bytes); b = POP(bytes); PUSH(b != a, 1); break;
        case 10: a = POP(bytes); b = POP(bytes); PUSH(b > a, 1); break;
        case 11: a = POP(bytes); b = POP(bytes); PUSH(b < a, 1); break;
        case 12: a = POP(bytes); pc = jump(pc, a, bytes); break;
        case 13: a = POP(bytes); if (POP(1)) pc = jump(pc, a, bytes); break;
        case 14: a = POP(bytes); stack_push(other, pc, 2); pc = jump(pc, a, bytes); break;
        case 15: a = POP(bytes); stack_push(other, a, bytes); break;
        case 16: a = POP(1); PUSH(mem_get(a, bytes, 0xff), bytes); break;
        case 17: a = POP(1); b = POP(bytes); mem_set(a, b, bytes, 0xff); break;
        case 18: a = POP(1); PUSH(mem_get((uint16_t)(pc + (int8_t)a), bytes, 0xffff), bytes); break;
        case 19: a = POP(1); b = POP(bytes); mem_set((uint16_t)(pc + (int8_t)a), b, bytes, 0xffff); break;
        case 20: a = POP(2); PUSH(mem_get(a, bytes, 0xffff), bytes); break;
        case 21: a = POP(2); b = POP(bytes); mem_set(a, b, bytes, 0xffff); break;
        case 22:
            a = POP(1);
            if (fault) break;
            b = input(a);
            if (bytes == 2) b = b * 256 + input((uint8_t)(a + 1));
            PUSH(b, bytes);
            break;
        case 23:
            a = POP(1); b = POP(bytes);
            if (fault) break;
            if (bytes == 2) output(a++, b >> 8);
            output((uint8_t)a, b & 255);
            break;
        case 24: a = POP(bytes); b = POP(bytes); PUSH(b + a, bytes); break;
        case 25: a = POP(bytes); b = POP(bytes); PUSH(b - a, bytes); break;
        case 26: a = POP(bytes); b = POP(bytes); PUSH(b * a, bytes); break;
        case 27: a = POP(bytes); b = POP(bytes); if (a) PUSH(b / a, bytes); else if (!fault) fault = 3; break;
        case 28: a = POP(bytes); b = POP(bytes); PUSH(b & a, bytes); break;
        case 29: a = POP(bytes); b = POP(bytes); PUSH(b | a, bytes); break;
        case 30: a = POP(bytes); b = POP(bytes); PUSH(b ^ a, bytes); break;
        case 31: a = POP(1); b = POP(bytes); PUSH((b >> (a & 15)) << (a >> 4), bytes); break;
        }
#undef POP
#undef PUSH
        if (fault) {
            unsigned trap = port16(0);
            if (!trap || handler) return;
            unsigned reason = fault;
            work.depth = return_stack.depth = fault = 0;
            stack_push(&work, location, 2);
            stack_push(&work, instruction, 1);
            stack_push(&work, reason, 1);
            pc = trap;
            handler = 1;
        }
    }
    if (!exit_state) fault = 4;
}
