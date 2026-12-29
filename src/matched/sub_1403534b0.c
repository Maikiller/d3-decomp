extern char g_14152c6f0;
extern int g_1413ef6dc;
char *sub_1401983c0(char *);
int sub_1403534b0(void) {
    char *p = sub_1401983c0(&g_14152c6f0);
    if (*(unsigned char *)(p + 0x18) & 4) return g_1413ef6dc != 0;
    return 0;
}
