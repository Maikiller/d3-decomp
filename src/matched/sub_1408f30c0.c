extern void *g_141804fc8;
extern void sub_1408f3150(void);
void *sub_1408f30c0(void)
{
    if (!g_141804fc8)
        sub_1408f3150();
    return g_141804fc8;
}
