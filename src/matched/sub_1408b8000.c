extern void *g_1417eec80;
extern void sub_1408b80f0(void);
void *sub_1408b8000(void)
{
    if (!g_1417eec80)
        sub_1408b80f0();
    return g_1417eec80;
}
