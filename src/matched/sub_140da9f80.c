extern int sub_140daed70(void *, unsigned *, int);
extern int sub_140dae8a0(void *, unsigned *, int);
int sub_140da9f80(char *p, unsigned v) {
    if (v >= 0x10000) return 0;
    if (p[0x20] & 1) return sub_140daed70(p, &v, 0);
    return sub_140dae8a0(p, &v, 0);
}
