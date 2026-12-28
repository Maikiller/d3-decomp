extern void *g_141809740;
extern void sub_1409bb250(void);
void *sub_1409bb1f0(void)
{
    if (!g_141809740)
        sub_1409bb250();
    return g_141809740;
}
