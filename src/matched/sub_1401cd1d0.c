extern char *sub_1401c9910(void);
extern void sub_1401756f0(void *, int);

void sub_1401cd1d0(void)
{
    char *p = sub_1401c9910();
    sub_1401756f0(*(void **)(p + 0x138), 0);
    *(void **)(p + 0x138) = 0;
    *(int *)(p + 0x154) = 0;
    *(void **)(p + 0x140) = 0;
    *(void **)(p + 0x148) = 0;
}
