extern void *g_141804fe0;
extern void sub_1408f3150(void);
void *sub_1408f3060(void)
{
    if (!g_141804fe0)
        sub_1408f3150();
    return g_141804fe0;
}
