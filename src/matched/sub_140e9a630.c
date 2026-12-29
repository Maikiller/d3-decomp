void sub_140e9a140(void *, unsigned char);

void sub_140e9a630(void *p, unsigned value)
{
    sub_140e9a140(p, value >> 0x8);
    sub_140e9a140(p, (unsigned char)value);
}
