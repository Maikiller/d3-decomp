void sub_140175be0(void* p);
void sub_140175470(void* p, unsigned __int64 n);
extern void* vt_141063ad0[];
struct Arr { void* p; __int64 n; __int64 cap; __forceinline ~Arr() { if (cap >= 0) sub_140175be0(p); } };
struct Pair { Arr a; __int64 x, y; Arr b; };
struct M {
    union { Pair pr; char raw[0x50]; };
    char init;
    __forceinline M() {}
    __forceinline ~M() { if (init) pr.~Pair(); }
};
struct C {
    void** vt; M m;
    __forceinline ~C() { vt = vt_141063ad0; }
};
extern "C" void* sub_14056ca10(C* t, unsigned int f)
{
    t->~C();
    if (f & 1) sub_140175470(t, 0x70);
    return t;
}
