extern int g_141402d18;
int sub_14076e730(void *, int);
int sub_140841da0(char *p) {
    return *(int *)(p + 0x90) == g_141402d18 && sub_14076e730(p, 0xfffff57b) >= 0x7d;
}
