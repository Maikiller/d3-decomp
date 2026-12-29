extern void *sub_1401c4cc0(void);
extern void sub_1404a33f0(int, void *, int, void *);
extern int g_1413efee4;
extern void sub_1403e7a50(void);

void sub_1403e7a10(void *context)
{
    __int64 value;
    sub_1404a33f0(0x13e, &value, 8, sub_1401c4cc0());
    g_1413efee4 = 1;
    sub_1403e7a50();
}
