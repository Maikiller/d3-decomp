extern "C" void sub_140b78e80(void *, int);
extern "C" void sub_140b875d0(void *, unsigned);
extern "C" void sub_140be4550(__int64 *p, unsigned n)
{
    if (*p == 0)
        sub_140b78e80(p, *(int *)((char *)p + 0x20));
    sub_140b875d0(p, n >= 8 ? n : 8);
}
