extern "C" {
extern char *g_141808520;
extern void *g_14180aec8;
void *sub_14094cff0(void);
void sub_14093a720(void)
{
    void *r = sub_14094cff0();
    char *p = g_141808520;
    *(void **)p = r;
    *(int *)(p + 0x8) = 0;
    *(void **)(p + 0x10) = g_14180aec8;
}
}
