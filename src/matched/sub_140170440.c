extern void sub_1401709b0(void *);
void sub_140170440(char *p)
{
    *(void **)(p + 0x40) = 0;
    *(int *)(p + 0x64) = 0;
    *(void **)(p + 0x28) = 0;
    sub_1401709b0(p);
}
