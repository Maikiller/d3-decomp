void sub_140525a50(char *s, int v)
{
    unsigned int old = *(unsigned int *)(s + 0x28);
    unsigned int f = v ? old | 0x40 : old & ~0x40u;
    if (f != old)
        *(int *)(s + 0x158) = 1;
    *(unsigned int *)(s + 0x20) |= 0x1;
    *(unsigned int *)(s + 0x28) = f;
}
