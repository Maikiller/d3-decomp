extern "C" void sub_140b876e0(void *, int);
extern "C" void sub_140b875d0(void *, unsigned);
extern "C" void sub_140b87750(__int64 *p, unsigned n)
{
    if (*p == 0)
        sub_140b876e0(p, *(int *)((char *)p + 0x20));
    sub_140b875d0(p, n >= 8 ? n : 8);
}
