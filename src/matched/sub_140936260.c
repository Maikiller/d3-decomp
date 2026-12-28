void sub_140935900(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140936260(void *s, unsigned int f)
{
    sub_140935900(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
