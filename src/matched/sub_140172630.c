extern char *g_14146dcc0;
extern void (*g_140fc25b0)(char *, const char *, int);
void sub_140172630(const char *src) {
    char *p = g_14146dcc0;
    if (p) {
        g_140fc25b0(p + 0xab50, src, 0x103);
        *(unsigned char *)(p + 0xac53) = 0;
    }
}
