extern void *g_141809a68;
extern void sub_1409c9010(void);
void *sub_1409c8fe0(void)
{
    if (!g_141809a68)
        sub_1409c9010();
    return g_141809a68;
}
