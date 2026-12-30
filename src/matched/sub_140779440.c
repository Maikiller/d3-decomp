extern int sub_14077c4e0(int);
extern char **sub_14077a8b0(void);
char *sub_140779440(char *p, int n) {
    *(int *)(p) = n;
    __int64 offset = (__int64)sub_14077c4e0(n) * 0x70;
    *(char **)(p + 8) = *(char **)(*sub_14077a8b0() + offset);
    return p;
}
