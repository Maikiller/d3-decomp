extern "C" { extern char *g_1416f5250; extern char g_141482340; void sub_14019c3d0(void *, int *, int); char *sub_14036fb10(void); void sub_140266a10(void *); }
extern "C" void sub_140198760(void)
{
    if (*(__int64 *)(g_1416f5250 + 0xb08)) {
        {
            int v = 5;
            sub_14019c3d0(&g_141482340, &v, 0);
        }
        sub_140266a10(*(void **)(sub_14036fb10() + 0x40));
    }
}
