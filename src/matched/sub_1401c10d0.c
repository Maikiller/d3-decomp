char *sub_1401c4cc0(void);
void sub_1404a33f0(int, void *, int, void *);
void sub_1401c10d0(void)
{
    char *p = sub_1401c4cc0();
    if (p) { __int64 zero = 0;
    sub_1404a33f0(188, &zero, 8, p);
    *(int *)(p + 0xb350) = -1;
    }
}
