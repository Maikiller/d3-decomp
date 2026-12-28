extern void *g_1417f68a0;
extern void sub_1408c7db0(void *);
extern void sub_140175470(void *, int);
void sub_1408c7df0(void)
{
    void *p = g_1417f68a0;
    if (p) {
        sub_1408c7db0(p);
        sub_140175470(p, 0x8d8);
    }
    g_1417f68a0 = 0;
}
