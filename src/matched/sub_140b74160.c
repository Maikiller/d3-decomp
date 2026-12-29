extern int (*g_140fc1a10)(__int64), (*g_140fc1660)(void);
int sub_140b74160(__int64 *p) {
    if (*p!=-1) {
        if (!g_140fc1a10(*p)) return g_140fc1660();
        *p = -1;
    }
    return 0;
}
