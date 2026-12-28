extern void *sub_140113ee0(void);
extern int g_141707b10;
extern char ***(*g_140fc18f0)(int);
extern void sub_140173530(void *);
extern void sub_1401756f0(void *,void *);
void sub_14083a740(void) {
    void *ctx = sub_140113ee0();
    char *base = **g_140fc18f0(g_141707b10);
    sub_140173530(*(void **)(base + 0x1a0));
    sub_1401756f0(*(void **)(base + 0x1a0), ctx);
    *(void **)(base + 0x1a0) = 0;
}
