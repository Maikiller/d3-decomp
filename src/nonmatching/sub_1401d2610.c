extern char *sub_1401d2470(int);
extern void sub_1401c96e0(void *, void *);
extern void sub_1401d25d0(int, void *);

void sub_1401d2610(int index, float value)
{
    char *p = sub_1401d2470(index);
    if (!index) {
        struct Block { int data[4];
    } tmp;
        sub_1401c96e0(p, &tmp);
        *(struct Block *)(p + 0x24) = tmp;
    }
    *(float *)(p + 0x48) = value;
    sub_1401d25d0(index, p);
}
