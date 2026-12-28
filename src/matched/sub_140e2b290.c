void sub_140e2b200(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140e2b290(void *s, unsigned int f)
{
    sub_140e2b200(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
