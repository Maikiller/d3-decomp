extern char g_14161b8e0[];
extern char *sub_1401983c0(char *);
extern void (*g_141672620)(void *);
typedef void (*Method)(char *, int);
void sub_140353080(void *p) {
    char *obj = sub_1401983c0(g_14161b8e0);
    (*(Method *)(*(char **)obj + 0x48))(obj, 0);
    if (g_141672620) g_141672620(p);
}
