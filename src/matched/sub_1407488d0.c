void sub_140748580(void *);
void sub_140175470(void *, unsigned long long);
void *sub_1407488d0(void *s, unsigned int f)
{
    sub_140748580(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
