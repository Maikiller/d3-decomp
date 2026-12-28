extern void *g_141808bd8;
extern void sub_14097b100(void);
void *sub_14097af50(void)
{
    if (!g_141808bd8)
        sub_14097b100();
    return g_141808bd8;
}
