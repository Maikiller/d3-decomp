extern void *g_141808c50;
extern void sub_14097b100(void);
void *sub_14097ad70(void)
{
    if (!g_141808c50)
        sub_14097b100();
    return g_141808c50;
}
