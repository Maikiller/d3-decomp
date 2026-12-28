extern int g_141707b10;
extern char ***(*g_140fc18f0)(int);
extern void sub_140174030(void *, void *);
void sub_14076dc50(void **p) {
    char *ctx = **g_140fc18f0(g_141707b10);
    sub_140174030(*(void **)(ctx + 0x1d8), *p);
    *p = 0;
}
