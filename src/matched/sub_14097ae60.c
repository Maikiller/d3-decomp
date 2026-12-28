extern void *g_141808c00;
extern void sub_14097b100(void);
void *sub_14097ae60(void)
{
    if (!g_141808c00)
        sub_14097b100();
    return g_141808c00;
}
