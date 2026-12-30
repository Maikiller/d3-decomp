extern int (*g_140fc20f0)(void *, void *, int);
extern int (*g_140fc2030)(void);
extern char g_14120b4d8;
void sub_140eb5840(char *, int);
int sub_140eb5540(char *p, void *addr) {
    int result = g_140fc20f0(*(void **)(p + 0x8), addr, 0x10);
    if (!result) return result;
    sub_140eb5840(&g_14120b4d8, g_140fc2030());
    return 1;
}
