/* Appended to user/lib/sdl/SDL.c when KTCC links SDL video, input or audio.
 * k64_call6 returns the same RAX:RDX pair as the native sdl_sys shim. */
extern Result k64_call6(long,long,long,long,long,long,long);

Result sdl_sys(long service,long a,long b,long c,long d,long e)
{
    return k64_call6(service,a,b,c,d,e,0);
}

Result sdl_keyboard(void)
{
    long scalar,scan;
    unsigned flags;
    /* SYSTEM_READ_KEY_EVENT snapshots the modifiers in R9. KTCC 0.9.26's
       inline assembler only names the first eight integer registers, so
       encode mov %r9d,%ecx explicitly before storing the three outputs. */
    __asm__ volatile("mov $13, %%eax; mov $204, %%edi; syscall; .byte 0x44,0x89,0xc9"
                     : "=a"(scalar), "=d"(scan), "=c"(flags) : : "edi","memory");
    return (Result){scalar,(scan&511)|((long)flags<<16)};
}

/* x86-64 aligned word loads and stores already have acquire and release
 * ordering. The memory clobber also orders KTCC's accesses to callback
 * data. An XCHG with memory acquires the lock atomically on all CPUs. */
static unsigned audio_load(unsigned *p)
{
    unsigned value;
    __asm__ volatile("movl (%%rdi), %%eax" : "=a"(value) : "D"(p) : "memory");
    return value;
}

static void audio_store(unsigned *p,unsigned value)
{
    __asm__ volatile("movl %%eax, (%%rdi)" : : "a"(value), "D"(p) : "memory");
}

static unsigned audio_exchange(unsigned *p)
{
    unsigned value=1;
    __asm__ volatile("xchgl %%eax, (%%rdi)" : "+a"(value) : "D"(p) : "memory");
    return value;
}
