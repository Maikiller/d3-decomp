extern void *g_1417eec50;
extern void sub_1408b80f0(void);
void *sub_1408b8090(void)
{
    if (!g_1417eec50)
        sub_1408b80f0();
    return g_1417eec50;
}
