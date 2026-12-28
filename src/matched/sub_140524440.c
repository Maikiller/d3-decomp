void sub_140524440(char *s, int bit, int on)
{
    unsigned int old = *(unsigned int *)(s + 0xf4);
    unsigned int f = on ? old | (1 << bit) : old & ~(1 << bit);
    if (f != old)
        *(int *)(s + 0x15c) = 1;
    *(unsigned int *)(s + 0x50) |= 0x40000;
    *(unsigned int *)(s + 0xf4) = f;
}
