extern void sub_140b91990(void *, unsigned);
void sub_140b91260(char *p, unsigned n) {
    if (n >= *(unsigned *)(p + 0x10) && n > (*(unsigned *)(p + 0x14) & 0x7fffffff))
        sub_140b91990(p, n);
    *(unsigned *)(p + 0x10) = n;
}
