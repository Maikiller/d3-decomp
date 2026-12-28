extern void *g_1417e9500;
extern void sub_1408b1e20(void);
void *sub_1408b1b50(void)
{
    if (!g_1417e9500)
        sub_1408b1e20();
    return g_1417e9500;
}
