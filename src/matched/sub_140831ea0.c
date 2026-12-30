void sub_140175490(char *, int);
void sub_140831ea0(char *p) {
    sub_140175490(p, 0x20);
    *(int *)(p + 0x0) = 0;
    *(int *)(p + 0x4) = -1;
    *(__int64 *)(p + 0xc) = -1;
    *(__int64 *)(p + 0x14) = -1;
    *(int *)(p + 0x1c) = -1;
}
