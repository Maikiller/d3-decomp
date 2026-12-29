extern char g_141521590, *g_14166f090;
extern char *sub_1401983c0(void *);
int sub_140345620(char *p) {
    if (sub_1401983c0(&g_141521590)[0x18] & 4) return g_14166f090 == p;
    return 0;
}
