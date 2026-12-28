extern "C" void sub_140b8bb40(void *, int);
extern "C" void sub_140b8b9a0(void *, unsigned);
extern "C" void sub_140b8bc30(__int64 *p, unsigned n)
{
    if (*p == 0)
        sub_140b8bb40(p, *(int *)((char *)p + 0x20));
    sub_140b8b9a0(p, n >= 8 ? n : 8);
}
