void sub_1403c9a80(int);
void sub_1403c7930(char *, int);
void sub_1403c9340(char *p)
{
    sub_1403c9a80(*(int *)(p + 0x8));
    sub_1403c9a80(*(int *)(p + 0xc));
    sub_1403c7930(p, *(int *)(p + 0x1c));
}
