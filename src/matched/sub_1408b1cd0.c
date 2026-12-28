extern void *g_1417e94e0;
extern void sub_1408b1e20(void);
void *sub_1408b1cd0(void)
{
    if (!g_1417e94e0)
        sub_1408b1e20();
    return g_1417e94e0;
}
