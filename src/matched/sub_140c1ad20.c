extern void sub_140ba98b0(void *, unsigned);
void sub_140c1ad20(char *p, unsigned n) {
    if (n >= *(unsigned *)(p + 0x10) && n > (*(unsigned *)(p + 0x14) & 0x7fffffff))
        sub_140ba98b0(p, n);
    *(unsigned *)(p + 0x10) = n;
}
