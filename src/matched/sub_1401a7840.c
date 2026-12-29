extern void sub_1401a9290(char *);
extern unsigned *sub_1401a7800(char *, unsigned short);
extern void sub_140175490(void *, int);
unsigned sub_1401a7840(char *p) {
    unsigned short idx;
    unsigned *e;
    unsigned id;
    if (*(int *)(p + 0x114) == 0)
        sub_1401a9290(p);
    idx = *(unsigned short *)(p + 0x112);
    e = sub_1401a7800(p, idx);
    *(unsigned short *)(p + 0x112) = *(unsigned short *)((char *)e + 0x4);
    sub_140175490(e, 0x18);
    --*(int *)(p + 0x114);
    id = (*(unsigned short *)(p + 0x110) << 0x10) | idx;
    *e = id;
    if (id == 0xffffffff) {
        ++*(unsigned short *)(p + 0x110);
        *e = (*(unsigned short *)(p + 0x110) << 0x10) | idx;
    }
    ++*(unsigned short *)(p + 0x110);
    ++*(int *)(p + 0x10c);
    if (*(unsigned short *)(p + 0x108) == 0xffff || *(unsigned short *)(p + 0x108) < idx)
        *(unsigned short *)(p + 0x108) = idx;
    return *e;
}
