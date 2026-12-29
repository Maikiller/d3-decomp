extern unsigned g_141707b10;
extern char *g_1416f64c0;
extern char ***(*g_140fc18f0)(unsigned);

void *sub_140744fd0(void) {
    char *p = **g_140fc18f0(g_141707b10);
    void *value = *(void **)(p + 0x1b0);
    return value ? value : g_1416f64c0 + 0x88;
}
