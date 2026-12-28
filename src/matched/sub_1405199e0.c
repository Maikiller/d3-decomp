int sub_1405199e0(char *s)
{
    int r = *(int *)(s + 0x1788);
    *(int *)(s + 0x1788) = 0;
    return r;
}
