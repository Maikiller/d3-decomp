extern void sub_1401cf9e0(void *);
extern void sub_140175490(void *, int);

char *sub_1401cfa30(char *p)
{
    sub_1401cf9e0(p);
    sub_1401cf9e0(p + 0x38);
    *(__int64 *)(p + 0x100) = 0;
    *(int *)(p + 0x108) = 0;
    sub_140175490(p + 0x70, 0x48);
    sub_140175490(p + 0xb8, 0x48);
    return p;
}
