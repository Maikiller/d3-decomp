extern "C" void sub_140b8bae0(void *, int);
extern "C" void sub_140b8b760(void *, unsigned);
extern "C" void sub_140b8bbb0(__int64 *p, unsigned n)
{
    if (*p == 0)
        sub_140b8bae0(p, *(int *)((char *)p + 0x20));
    sub_140b8b760(p, n >= 8 ? n : 8);
}
