extern void *g_1417a8b10;
void sub_14085f0b0(void);
void *sub_14085ed80(void)
{
    if (!g_1417a8b10)
        sub_14085f0b0();
    return g_1417a8b10;
}
