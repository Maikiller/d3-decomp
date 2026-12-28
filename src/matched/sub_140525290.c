void sub_140525290(char *s, int v)
{
    if (*(int *)(s + 0x38) != v) {
        *(int *)(s + 0x20) |= 8;
        *(int *)(s + 0x38) = v;
        *(int *)(s + 0x158) = 1;
    }
}
