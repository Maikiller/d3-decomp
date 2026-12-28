void sub_1401983c0(void *);
void sub_140510d20(char *p) {
    sub_1401983c0(p + 0x238);
    *(int *)((char *)p + 0x4d0) |= 0x8;
    *(int *)((char *)p + 0x4d4) |= 0x7;
}
