extern void *g_14178f880;
void sub_1407c5800(void);
void *sub_1407c4d80(void)
{
    if (!g_14178f880)
        sub_1407c5800();
    return g_14178f880;
}
