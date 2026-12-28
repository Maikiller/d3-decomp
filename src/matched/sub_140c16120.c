extern int (*g_140fc1860)(void *);
extern int (*g_140fc1660)(void);
extern int g_141179700;
int sub_140c16120(void **p) {
    if (!g_140fc1860(*p)) return g_140fc1660();
    return g_141179700;
}
