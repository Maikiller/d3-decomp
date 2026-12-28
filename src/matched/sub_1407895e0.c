void sub_140787280(void *);
void sub_140175470(void *, unsigned long long);
void *sub_1407895e0(void *s, unsigned int f)
{
    sub_140787280(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
