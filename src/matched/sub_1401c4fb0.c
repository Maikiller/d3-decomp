void *sub_14073f240(void);
int sub_1401c4e30(void *);
void *sub_14073f600(void *);
int sub_1401c4fb0(void)
{
    void *p = sub_14073f240();
    while (p) { if (!sub_1401c4e30(p)) return 0;
    p = sub_14073f600(p);
    } return 1;
}
