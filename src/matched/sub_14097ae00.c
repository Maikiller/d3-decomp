extern void *g_141808c20;
extern void sub_14097b100(void);
void *sub_14097ae00(void)
{
    if (!g_141808c20)
        sub_14097b100();
    return g_141808c20;
}
