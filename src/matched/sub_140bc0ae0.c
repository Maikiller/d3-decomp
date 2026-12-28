extern "C" void sub_140bc0ab0(void *, int);
extern "C" void sub_140bc09b0(void *, unsigned);
extern "C" void sub_140bc0ae0(__int64 *p, unsigned n)
{
    if (*p == 0)
        sub_140bc0ab0(p, *(int *)((char *)p + 0x20));
    sub_140bc09b0(p, n >= 8 ? n : 8);
}
