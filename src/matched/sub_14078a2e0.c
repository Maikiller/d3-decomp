void sub_140787d80(void *);
void sub_140175470(void *, unsigned long long);
void *sub_14078a2e0(void *s, unsigned int f)
{
    sub_140787d80(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
