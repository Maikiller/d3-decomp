extern void sub_14051d2f0(void *, int *, int, int);

void sub_1401ecd20(char *p, int value)
{
    int *slot = (int *)(p + 0x4d8);
    if (*slot != value) sub_14051d2f0(p + 0x4dc, slot, value, 1);
}
