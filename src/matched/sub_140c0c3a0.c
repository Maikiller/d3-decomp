extern "C" void sub_140c0c370(void *, int);
extern "C" void sub_140c0c270(void *, unsigned);
extern "C" void sub_140c0c3a0(__int64 *p, unsigned n)
{
    if (*p == 0)
        sub_140c0c370(p, *(int *)((char *)p + 0x20));
    sub_140c0c270(p, n >= 8 ? n : 8);
}
