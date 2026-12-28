extern void *g_141808c40;
extern void sub_14097b100(void);
void *sub_14097ae30(void)
{
    if (!g_141808c40)
        sub_14097b100();
    return g_141808c40;
}
