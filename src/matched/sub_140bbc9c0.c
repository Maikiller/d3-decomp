extern "C" void sub_140bbc990(void *, int);
extern "C" void sub_140bbc890(void *, unsigned);
extern "C" void sub_140bbc9c0(__int64 *p, unsigned n)
{
    if (*p == 0)
        sub_140bbc990(p, *(int *)((char *)p + 0x20));
    sub_140bbc890(p, n >= 8 ? n : 8);
}
