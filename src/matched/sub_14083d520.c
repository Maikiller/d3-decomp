extern void sub_140175490(void *, int);
void sub_14083d520(void *a, char *p)
{
    sub_140175490(p, 0x28);
    *(long long *)(p + 0xc) = 0;
    *(long long *)(p + 0x18) = 0;
    *(int *)(p + 0x14) = 0;
}
