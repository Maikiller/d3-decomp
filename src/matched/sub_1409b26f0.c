extern void *g_1418095f0;
extern void sub_1409b2750(void);
void *sub_1409b26f0(void)
{
    if (!g_1418095f0)
        sub_1409b2750();
    return g_1418095f0;
}
