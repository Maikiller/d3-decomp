void sub_140f3c880(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140f3c900(void *s, unsigned int f)
{
    sub_140f3c880(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
