void sub_14071ec80(void *);
void sub_140175470(void *, unsigned long long);
void *sub_14071ee20(void *s, unsigned int f)
{
    sub_14071ec80(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
