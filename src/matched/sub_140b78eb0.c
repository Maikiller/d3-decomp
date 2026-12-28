extern "C" void sub_140b78e80(void *, int);
extern "C" void sub_140b78d80(void *, unsigned);
extern "C" void sub_140b78eb0(__int64 *p, unsigned n)
{
    if (*p == 0)
        sub_140b78e80(p, *(int *)((char *)p + 0x20));
    sub_140b78d80(p, n >= 8 ? n : 8);
}
