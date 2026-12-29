extern "C" void sub_140175be0(void *);
extern "C" void sub_140175470(void *, unsigned __int64);
struct Str { char *p; __int64 n; __int64 cap; char rest[0x10];
    ~Str() { if (cap >= 0) sub_140175be0(p); }
    void operator delete(void *q, unsigned __int64 sz) { sub_140175470(q, sz); } };
struct M { virtual ~M(); };
extern "C" Str *g_14180aec8;
extern "C" char *g_141808a70;
extern "C" void sub_14096d570(char *self)
{
    Str *s = *(Str **)(self + 0x30);
    if (s != g_14180aec8 && s) delete s;
    s = *(Str **)(self + 0x38);
    if (s != g_14180aec8 && s) delete s;
    if (self != g_141808a70) {
        delete *(M **)(self + 0x18);
        delete *(M **)(self + 0x20);
        delete *(M **)(self + 0x28);
    }
}
