void sub_140788640(void *);
void sub_140175470(void *, unsigned long long);
void *sub_14078ac60(void *s, unsigned int f)
{
    sub_140788640(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
