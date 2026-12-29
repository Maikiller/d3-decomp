int sub_140d0c310(char *, unsigned __int64, unsigned __int64, unsigned __int64);
int sub_140d14ab0(char *p, unsigned __int64 a, unsigned __int64 b, unsigned __int64 c, char *v) {
    int r = sub_140d0c310(p, a, b, c);
    if (r) return r;
    *(int *)(p + 0x200) = 0;
    *(char **)(p + 0x208) = v;
    return 0;
}
