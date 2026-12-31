/* Native implementation of the API described by the COFF export table. */
unsigned long wide_add(unsigned long x) {
    return x + 0x100000000UL;
}
