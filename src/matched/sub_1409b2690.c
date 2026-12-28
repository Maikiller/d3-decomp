extern void *g_1418095d8;
extern void sub_1409b2750(void);
void *sub_1409b2690(void)
{
    if (!g_1418095d8)
        sub_1409b2750();
    return g_1418095d8;
}
