extern void *g_141808c48;
extern void sub_14097b100(void);
void *sub_14097add0(void)
{
    if (!g_141808c48)
        sub_14097b100();
    return g_141808c48;
}
