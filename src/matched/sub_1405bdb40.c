void sub_1405bd990(void *);
void sub_140175470(void *, unsigned long long);
void *sub_1405bdb40(void *s, unsigned int f)
{
    sub_1405bd990(s);
    if (f & 1) sub_140175470(s, 0x590);
    return s;
}
