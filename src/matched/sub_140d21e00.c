extern void sub_140d1f610(char *);
extern char g_1411babe0[];
char *sub_140d21e00(char *p) {
    sub_140d1f610(p);
    *(char **)p = g_1411babe0;
    *(__int64 *)(p + 0x160) = 0;
    *(__int64 *)(p + 0x168) = 0;
    *(int *)(p + 0x180) = 0;
    return p;
}
