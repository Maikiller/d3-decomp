void sub_140efe5f0(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140efed30(void *s, unsigned int f)
{
    sub_140efe5f0(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
