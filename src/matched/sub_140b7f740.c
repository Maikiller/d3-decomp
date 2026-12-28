extern "C" void sub_140b7f710(void *, int);
extern "C" void sub_140b7f630(void *, unsigned);
extern "C" void sub_140b7f740(__int64 *p, unsigned n)
{
    if (*p == 0)
        sub_140b7f710(p, *(int *)((char *)p + 0x20));
    sub_140b7f630(p, n >= 8 ? n : 8);
}
