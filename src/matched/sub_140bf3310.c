extern void sub_140bf4390(void *, unsigned);

char *sub_140bf3310(void *p) {
    if ( *(unsigned *)((char *)p + 0x10) == *(unsigned *)((char *)p + 0x14))
        sub_140bf4390(p, *(unsigned *)((char *)p + 0x10) + 1);
    return *(char **)((char *)p + 0x8) + (unsigned __int64)((*(unsigned *)((char *)p + 0x10))++) * 0x20;
}
