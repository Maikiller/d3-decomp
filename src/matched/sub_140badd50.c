extern "C" void sub_140badcb0(void *, int);
extern "C" void sub_140badb90(void *, unsigned);
extern "C" void sub_140badd50(__int64 *p, unsigned n)
{
    if (*p == 0)
        sub_140badcb0(p, *(int *)((char *)p + 0x20));
    sub_140badb90(p, n >= 8 ? n : 8);
}
