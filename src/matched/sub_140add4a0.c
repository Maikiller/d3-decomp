typedef unsigned (*Read)(void *);
unsigned sub_140af83c0(unsigned );
unsigned sub_140add4a0(void *p) {
    unsigned n = (*(Read **)p)[8](p);
    return n + (n < 0x80 ? 1 : sub_140af83c0(n));
}
