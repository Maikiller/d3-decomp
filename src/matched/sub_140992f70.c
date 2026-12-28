void sub_140992a70(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140992f70(void *s, unsigned int f)
{
    sub_140992a70(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
