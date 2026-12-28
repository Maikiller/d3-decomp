extern "C" {
extern char *g_141809e18;
extern void *g_14180aec8;
void *sub_14094cff0(void);
void sub_1409dce70(void)
{
    void *r = sub_14094cff0();
    char *p = g_141809e18;
    *(void **)p = r;
    *(int *)(p + 0x8) = 0;
    *(void **)(p + 0x10) = g_14180aec8;
}
}
