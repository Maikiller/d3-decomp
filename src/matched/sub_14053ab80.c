void sub_14053aad0(void *);
void sub_140175470(void *, unsigned long long);
void *sub_14053ab80(void *s, unsigned int f)
{
    sub_14053aad0(s);
    if (f & 1) sub_140175470(s, 0x728);
    return s;
}
