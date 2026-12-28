extern void *g_1418098a8;
extern void sub_1409c5f30(void);
void *sub_1409c58f0(void)
{
    if (!g_1418098a8)
        sub_1409c5f30();
    return g_1418098a8;
}
