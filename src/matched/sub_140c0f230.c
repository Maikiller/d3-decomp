extern "C" void sub_140c0f200(void *, int);
extern "C" void sub_140b874c0(void *, unsigned);
extern "C" void sub_140c0f230(__int64 *p, unsigned n)
{
    if (*p == 0)
        sub_140c0f200(p, *(int *)((char *)p + 0x20));
    sub_140b874c0(p, n >= 8 ? n : 8);
}
