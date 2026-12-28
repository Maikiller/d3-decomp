extern "C" void sub_140b8bb10(void *, int);
extern "C" void sub_140b8b880(void *, unsigned);
extern "C" void sub_140b8bbf0(__int64 *p, unsigned n)
{
    if (*p == 0)
        sub_140b8bb10(p, *(int *)((char *)p + 0x20));
    sub_140b8b880(p, n >= 8 ? n : 8);
}
