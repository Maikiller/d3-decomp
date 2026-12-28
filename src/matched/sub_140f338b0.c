void sub_140f33610(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140f338b0(void *s, unsigned int f)
{
    sub_140f33610(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
