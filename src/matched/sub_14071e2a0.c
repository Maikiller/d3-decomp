extern char g_141707b08;
extern int g_141707b10;
extern void sub_140eac840(void *), sub_14071e2d0(void);
extern char *(*g_140fc18f0)(int);
void sub_14071e2a0(void) {
    sub_140eac840(&g_141707b08);
    sub_14071e2d0();
    *(int *)(g_140fc18f0(g_141707b10) + 0xa0) = 0;
}
