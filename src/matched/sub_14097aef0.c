extern void *g_141808bf8;
extern void sub_14097b100(void);
void *sub_14097aef0(void)
{
    if (!g_141808bf8)
        sub_14097b100();
    return g_141808bf8;
}
