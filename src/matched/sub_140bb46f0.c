extern "C" void sub_140bb4680(void *, int);
extern "C" void sub_140b8b680(void *, unsigned);
extern "C" void sub_140bb46f0(__int64 *p, unsigned n)
{
    if (*p == 0)
        sub_140bb4680(p, *(int *)((char *)p + 0x20));
    sub_140b8b680(p, n >= 8 ? n : 8);
}
