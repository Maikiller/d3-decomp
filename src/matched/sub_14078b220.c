void sub_140788b90(void *);
void sub_140175470(void *, unsigned long long);
void *sub_14078b220(void *s, unsigned int f)
{
    sub_140788b90(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
