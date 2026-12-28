extern void *g_141804fe8;
extern void sub_1408f3150(void);
void *sub_1408f3120(void)
{
    if (!g_141804fe8)
        sub_1408f3150();
    return g_141804fe8;
}
