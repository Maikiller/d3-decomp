int sub_1404cc8b0(char *);
void sub_140175490(char *, int);
unsigned sub_1404cafc0(char *p) {
    if (!*(int *)(p + 0x114) && (!*(int *)(p + 0x118) || !sub_1404cc8b0(p))) return -1;
    unsigned short i = *(unsigned short *)(p + 0x112);
    char *q = *(char **)(p + 0x120) + (unsigned __int64)i * 0x2f8;
    *(unsigned short *)(p + 0x112) = *(unsigned short *)(q + 0x4);
    sub_140175490(q, 0x2f8);
    --*(int *)(p + 0x114);
    *(int *)(q + 0x0) = ((unsigned)*(unsigned short *)(p + 0x110) << 16) | i;
    if (*(int *)(q + 0x0) == -1) {
        ++*(unsigned short *)(p + 0x110);
        *(int *)(q + 0x0) = ((unsigned)*(unsigned short *)(p + 0x110) << 16) | i;
    } ++*(unsigned short *)(p + 0x110);
    ++*(int *)(p + 0x10c);
    if (*(unsigned short *)(p + 0x108) == 0xffff || *(unsigned short *)(p + 0x108) < i) *(unsigned short *)(p + 0x108) = i;
    return *(int *)(q + 0x0);
}
