void sub_140787a90(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140789f60(void *s, unsigned int f)
{
    sub_140787a90(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
