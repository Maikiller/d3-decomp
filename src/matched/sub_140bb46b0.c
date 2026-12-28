extern "C" void sub_140bb4650(void *, int);
extern "C" void sub_140b87b90(void *, unsigned);
extern "C" void sub_140bb46b0(__int64 *p, unsigned n)
{
    if (*p == 0)
        sub_140bb4650(p, *(int *)((char *)p + 0x20));
    sub_140b87b90(p, n >= 8 ? n : 8);
}
