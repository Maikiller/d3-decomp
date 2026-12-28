void sub_140265020(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140265300(void *s, unsigned int f)
{
    sub_140265020(s);
    if (f & 1) sub_140175470(s, 0x90);
    return s;
}
