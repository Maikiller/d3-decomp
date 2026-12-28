void sub_140f335a0(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140f33830(void *s, unsigned int f)
{
    sub_140f335a0(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
