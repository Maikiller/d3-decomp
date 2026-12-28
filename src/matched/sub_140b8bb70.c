extern "C" void sub_140b8bab0(void *, int);
extern "C" void sub_140b8b680(void *, unsigned);
extern "C" void sub_140b8bb70(__int64 *p, unsigned n)
{
    if (*p == 0)
        sub_140b8bab0(p, *(int *)((char *)p + 0x20));
    sub_140b8b680(p, n >= 8 ? n : 8);
}
