void sub_140558450(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140558530(void *s, unsigned int f)
{
    sub_140558450(s);
    if (f & 1) sub_140175470(s, 0x2788);
    return s;
}
