void sub_140525190(char *s, int v)
{
    if (*(int *)(s + 0x2c) != v) {
        *(int *)(s + 0x20) |= 2;
        *(int *)(s + 0x2c) = v;
        *(int *)(s + 0x158) = 1;
    }
}
