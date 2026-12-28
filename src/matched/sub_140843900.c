void sub_140843460(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140843900(void *s, unsigned int f)
{
    sub_140843460(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
