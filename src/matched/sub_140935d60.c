void sub_140935460(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140935d60(void *s, unsigned int f)
{
    sub_140935460(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
