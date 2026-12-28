extern "C" void sub_140b876b0(void *, int);
extern "C" void sub_140b874c0(void *, unsigned);
extern "C" void sub_140b87710(__int64 *p, unsigned n)
{
    if (*p == 0)
        sub_140b876b0(p, *(int *)((char *)p + 0x20));
    sub_140b874c0(p, n >= 8 ? n : 8);
}
