unsigned sub_140af83c0(unsigned);

unsigned sub_140970a20(char *p) {
    unsigned n = *(unsigned *)(p + 0x8);
    return (n < 0x80 ? 1 : sub_140af83c0(n)) + *(unsigned *)(p + 0x8);
}
