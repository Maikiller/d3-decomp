void sub_140748540(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140748890(void *s, unsigned int f)
{
    sub_140748540(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
