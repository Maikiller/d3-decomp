extern void *g_141801100;
extern void sub_1408e18d0(void);
void *sub_1408e1870(void)
{
    if (!g_141801100)
        sub_1408e18d0();
    return g_141801100;
}
