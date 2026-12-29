extern void sub_1401754a0(void *, const void *, unsigned __int64);

void sub_1401847f0(char *p, const void *src, unsigned count) {
    sub_1401754a0(p + 8 + *(unsigned *)(p + 0x308), src, count);
    *(unsigned *)(p + 0x308) += count;
}
