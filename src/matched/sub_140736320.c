extern unsigned g_141707b10;
extern char ***(*g_140fc18f0)(unsigned);
extern void *sub_140172fc0(void *);
extern void sub_140175490(void *, int);
void *sub_140736320(void)
{
    char *ctx = **g_140fc18f0(g_141707b10);
    void *p = sub_140172fc0(*(void **)(ctx + 0x1e0));
    sub_140175490(p, 0x120);
    return p;
}
