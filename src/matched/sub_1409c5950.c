extern void *g_1418098b0;
extern void sub_1409c5f30(void);
void *sub_1409c5950(void)
{
    if (!g_1418098b0)
        sub_1409c5f30();
    return g_1418098b0;
}
