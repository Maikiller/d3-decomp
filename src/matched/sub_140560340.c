void sub_140560330(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140560340(void *s, unsigned int f)
{
    sub_140560330(s);
    if (f & 1) sub_140175470(s, 0xa30);
    return s;
}
