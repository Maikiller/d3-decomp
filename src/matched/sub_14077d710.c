char *sub_1401757a0(unsigned __int64, int, char *, int);
void sub_1401a8ef0(char *, unsigned, char *);
void sub_14077d710(char *p) {
    unsigned total = *(int *)(p + 0x100) + *(int *)(p + 0x160);
    char *data = sub_1401757a0((unsigned __int64)(unsigned)*(int *)(p + 0x160) * 0x12e8, 0x80, *(char **)(p + 0x158), 0);
    sub_1401a8ef0(p + 0x120, (unsigned)*(int *)(p + 0x100) >> *(int *)(p + 0x168), data);
    unsigned short i = *(unsigned short *)(p + 0x100);
    char *q = data;
    while (i < total) {
        *(int *)(q + 0x0) = -1;
        *(unsigned short *)(q + 0x4) = ++i;
        q += 0x12e8;
    } *(unsigned short *)(data + (unsigned __int64)((unsigned)*(int *)(p + 0x160) - 1) * 0x12e8 + 0x4) = 0xffff;
    *(unsigned short *)(p + 0x112) = *(unsigned short *)(p + 0x100);
    *(int *)(p + 0x114) = total - *(int *)(p + 0x100);
    *(int *)(p + 0x100) = total;
}
