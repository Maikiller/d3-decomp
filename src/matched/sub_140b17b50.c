extern void *g_14180b000;
void sub_140b17be0(void);
void *sub_140b17b50(void)
{
    if (!g_14180b000)
        sub_140b17be0();
    return g_14180b000;
}
