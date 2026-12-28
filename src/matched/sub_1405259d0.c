void sub_1405259d0(char *s, int v)
{
    unsigned int old = *(unsigned int *)(s + 0xdc);
    unsigned int f = !v ? old | 0x40 : old & ~0x40u;
    if (f != old)
        *(int *)(s + 0x15c) = 1;
    *(unsigned int *)(s + 0x50) |= 0x8000;
    *(unsigned int *)(s + 0xdc) = f;
}
