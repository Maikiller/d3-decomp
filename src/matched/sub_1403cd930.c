extern void sub_1403d3c70(char *);
extern unsigned *sub_1403cd8b0(char *, unsigned short);
extern void sub_140175490(void *, int);
unsigned sub_1403cd930(char *p) {
    unsigned short idx;
    unsigned *e;
    unsigned id;
    if (*(int *)(p + 0x114) == 0)
        sub_1403d3c70(p);
    idx = *(unsigned short *)(p + 0x112);
    e = sub_1403cd8b0(p, idx);
    *(unsigned short *)(p + 0x112) = *(unsigned short *)((char *)e + 0x4);
    sub_140175490(e, 0x2c8);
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
