void sub_140935930(void *);
void sub_140175470(void *, unsigned long long);
void *sub_1409362a0(void *s, unsigned int f)
{
    sub_140935930(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
