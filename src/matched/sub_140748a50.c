void sub_140748770(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140748a50(void *s, unsigned int f)
{
    sub_140748770(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
