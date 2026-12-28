extern void sub_1401802d0(void *);
extern char g_140fce5e8[], g_140fce5f8[];
extern void *(*g_140fc16e0)(const char *);
extern void *(*g_140fc1960)(void *, const char *);
void **sub_1401802f0(void **p)
{
    sub_1401802d0(p);
    p[6] = p[7] = 0;
    *(int *)(p + 8) = 0;
    p[6] = g_140fc16e0(g_140fce5e8);
    if (p[6]) p[7] = g_140fc1960(p[6], g_140fce5f8);
    return p;
}
