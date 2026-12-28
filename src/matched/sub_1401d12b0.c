extern char *sub_1401d2470(int);
extern void sub_1401d25d0(int, char *);

void sub_1401d12b0(int x, int y)
{
    char *p = sub_1401d2470(0);
    *(int *)(p + 0x22c) = x;
    *(int *)(p + 0x230) = y;
    sub_1401d25d0(0, p);
}
