extern int (*g_140fc20a8)(int, void *, void *);
extern int g_141179700;
extern int sub_14092c450(void);
int sub_140c20ca0(void *a, void *b) {
    int result = g_140fc20a8(0x17, a, b);
    if (result == 0x1) return g_141179700;
    if (!result) return 0x2726;
    return sub_14092c450();
}
