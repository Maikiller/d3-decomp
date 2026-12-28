extern void *g_1418098d8;
extern void sub_1409c5f30(void);
void *sub_1409c5a70(void)
{
    if (!g_1418098d8)
        sub_1409c5f30();
    return g_1418098d8;
}
