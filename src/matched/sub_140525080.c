void sub_140525080(char *s, int v)
{
    unsigned int old = *(unsigned int *)(s + 0xdc);
    unsigned int f = v ? old | 0x20 : old & ~0x20u;
    if (f != old)
        *(int *)(s + 0x15c) = 1;
    *(unsigned int *)(s + 0x50) |= 0x8000;
    *(unsigned int *)(s + 0xdc) = f;
}
