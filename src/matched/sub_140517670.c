void sub_140517670(char *s)
{
    *(int *)(s + 0x4d0) |= 2;
    *(int *)(s + 0xc58) = (*(int *)(s + 0xc58) & ~0x400) | 0x800;
}
