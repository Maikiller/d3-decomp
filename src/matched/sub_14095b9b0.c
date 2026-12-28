void sub_14095b750(void *);
void sub_140175470(void *, unsigned long long);
void *sub_14095b9b0(void *s, unsigned int f)
{
    sub_14095b750(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
