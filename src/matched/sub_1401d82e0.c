extern int sub_140eadfa0(void *);
extern int (*g_140fc2158)(void *);
extern int (*g_140fc2128)(void *);

int sub_1401d82e0(int kind, void *p)
{
    if (kind == 3) return sub_140eadfa0(p);
    if (kind == 2) return g_140fc2158(p);
    return g_140fc2128(p);
}
