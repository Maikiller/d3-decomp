typedef int (*VF)(void *, int);
unsigned sub_1401f9db0(char *o)
{
    unsigned r = (*(unsigned *)(o + 0xc58) >> 11) & 4;
    if (!(*(VF **)o)[16](o, 7) && !(*(VF **)o)[16](o, 5)) r |= 1;
    return (*(unsigned char *)(o + 0xc58) & 0x10) ? r | 2 : r;
}
