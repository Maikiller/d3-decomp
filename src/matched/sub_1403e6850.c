extern int g_14167d9a8;
extern char g_14167d9a0[];
extern void *sub_1401c4cc0(void);
extern void sub_1404a33f0(int, void *, int, void *);
extern void sub_1403e67c0(void *);
void sub_1403e6850(int unused) {
    if (g_14167d9a8) {
        __int64 value;
        sub_1404a33f0(0x12b, &value, 8, sub_1401c4cc0());
    }
    sub_1403e67c0(g_14167d9a0);
}
