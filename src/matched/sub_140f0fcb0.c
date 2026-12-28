void sub_140f0fa30(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140f0fcb0(void *s, unsigned int f)
{
    sub_140f0fa30(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
