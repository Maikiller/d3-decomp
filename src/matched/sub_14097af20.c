extern void *g_141808bf0;
extern void sub_14097b100(void);
void *sub_14097af20(void)
{
    if (!g_141808bf0)
        sub_14097b100();
    return g_141808bf0;
}
