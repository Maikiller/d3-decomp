extern void sub_1401c34b0(void *);
extern void sub_1404a33f0(int, void *, int, void *);
extern unsigned *sub_1401c9910(void);

void sub_1401ceae0(char *p)
{
    __int64 key;
    if (*(int *)(p + 4) != -1) sub_1401c34b0(p);
    sub_1404a33f0(0x18c, &key, 8, p);
    *sub_1401c9910() &= ~64u;
}
