extern void *g_141804fd0;
extern void sub_1408f3150(void);
void *sub_1408f30f0(void)
{
    if (!g_141804fd0)
        sub_1408f3150();
    return g_141804fd0;
}
