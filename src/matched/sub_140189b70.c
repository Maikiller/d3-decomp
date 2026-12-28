struct H { unsigned short v; H *set(float f); };
H *H::set(float f)
{
    unsigned int x = *(unsigned int *)&f;
    unsigned short r = 0;
    unsigned int e = (x >> 23) & 0xff;
    if (e >= 0x70)
        r = (unsigned short)(e - 0x70);
    r = (unsigned short)((r << 10) | ((x >> 13) & 0x3ff));
    r |= (x >> 16) & 0x8000;
    v = r;
    return this;
}
