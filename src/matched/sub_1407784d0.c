char *sub_140778f40(void);
int sub_1406ee4e0(void);
void sub_1407784d0(void)
{
    char *p = sub_140778f40();
    if (p)
        *(int *)(p + 0x60) = sub_1406ee4e0();
}
