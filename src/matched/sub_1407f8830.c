void sub_1407f81a0(void *);
void sub_140175470(void *, unsigned long long);
void *sub_1407f8830(void *s, unsigned int f)
{
    sub_1407f81a0(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
