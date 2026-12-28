extern void *g_141809600;
extern void sub_1409b2750(void);
void *sub_1409b2600(void)
{
    if (!g_141809600)
        sub_1409b2750();
    return g_141809600;
}
