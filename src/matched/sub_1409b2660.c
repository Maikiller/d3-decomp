extern void *g_141809610;
extern void sub_1409b2750(void);
void *sub_1409b2660(void)
{
    if (!g_141809610)
        sub_1409b2750();
    return g_141809610;
}
