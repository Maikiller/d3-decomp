extern char *g_1416f5250;
extern char g_14105a500[];
extern __int64 sub_140113ee0(void);
extern void *sub_1404c62d0(void *, __int64, int);

void sub_1404c6ba0(void) {
    char *p = g_1416f5250;
    *(void **)(p + 0xa70) = sub_1404c62d0(g_14105a500, sub_140113ee0(), 0x100);
}
