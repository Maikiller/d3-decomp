extern char g_141521dd0;
extern void *g_1413ef250;
extern char *sub_1401983c0(void *);
int sub_140293e10(void *p) {
    if (sub_1401983c0(&g_141521dd0)[0x18] & 0x4)
        return g_1413ef250 == p;
    return 0;
}
