void sub_1403e1040(void *);
void sub_140175470(void *, unsigned long long);
void *sub_1403e1400(void *s, unsigned int f)
{
    sub_1403e1040(s);
    if (f & 1) sub_140175470(s, 0x1068);
    return s;
}
