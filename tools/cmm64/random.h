// Kolibri lib/random.h uses a process-local 32-bit state and RDTSC.
static dword __generator;
static int cmm_seeded;
static void randomize(void) {
    __generator=GetStartTime();
    cmm_seeded=1;
}
static dword cmm_random_step(dword limit,qword stamp) {
    if (!limit) return 0;
    dword mix=~((dword)stamp^(dword)(stamp>>32));
    dword rotated=(__generator>>3)|(__generator<<29);
    __generator=(rotated^0xdeadbeefu)+mix;
    return (mix+__generator)%limit;
}
static dword random(dword limit) {
    if (!cmm_seeded) randomize();
    return cmm_random_step(limit,__builtin_readcyclecounter());
}
