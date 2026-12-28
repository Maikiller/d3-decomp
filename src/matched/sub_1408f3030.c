extern void *g_141804fd8;
extern void sub_1408f3150(void);
void *sub_1408f3030(void)
{
    if (!g_141804fd8)
        sub_1408f3150();
    return g_141804fd8;
}
