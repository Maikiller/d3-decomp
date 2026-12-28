extern "C" void sub_140175be0(void *);
extern "C" void sub_140175470(void *, int);
extern "C" char *g_14180aec8;
struct S { void *data; __int64 a, cap; char pad[0x10];
  ~S() { if (cap >= 0) sub_140175be0(data); }
  void operator delete(void *p, size_t n) { sub_140175470(p, (int)n); } };
extern "C" void sub_1407c32c0(char *self)
{
    S *s = *(S **)(self + 0x18);
    if (s != (S *)g_14180aec8)
        delete s;
    s = *(S **)(self + 0x40);
    if (s != (S *)g_14180aec8)
        delete s;
}
