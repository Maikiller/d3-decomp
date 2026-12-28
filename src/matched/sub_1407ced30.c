extern unsigned g_141707b10;
extern char ***(*g_140fc18f0)(unsigned);
extern void *sub_140113ee0(void);
extern void sub_140173530(void *);
extern void sub_1401756f0(void *, void *);

void sub_1407ced30(void)
{
    char *p = **g_140fc18f0(g_141707b10);
    void *context = sub_140113ee0();
    void **slot = (void **)(p + 0x1e8);
    sub_140173530(*slot);
    sub_1401756f0(*slot, context);
    *slot = 0;
}
