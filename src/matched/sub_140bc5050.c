extern "C" void sub_140b7cbc0(void *, int);
extern "C" void sub_140bc4f40(void *, unsigned);
extern "C" void sub_140bc5050(__int64 *p, unsigned n)
{
    if (*p == 0)
        sub_140b7cbc0(p, *(int *)((char *)p + 0x20));
    sub_140bc4f40(p, n >= 8 ? n : 8);
}
