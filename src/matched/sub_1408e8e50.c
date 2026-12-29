extern "C" char g_1410892b0[], g_141089318[], g_14111ca28[];
extern "C" void sub_1403ed140(void *);
extern "C" void sub_1408ed880(void *);
struct M { M() { sub_1403ed140(this); } ~M(); char d[0x38]; };
struct B { void *vt; __forceinline B() { *(void *volatile *)this = g_1410892b0; *(void *volatile *)this = g_141089318; *(void *volatile *)this = g_14111ca28; } };
struct D : B { M m; D(); };
D::D() {
    *(__int64 *)((char *)this + 0x40) = 0;
    *(__int64 *)((char *)this + 0x48) = 0;
    *(int *)((char *)this + 0x50) = 0;
    sub_1408ed880(this);
}
inline void *operator new(unsigned __int64, void *p) { return p; }
extern "C" void sub_1408e8e50(D *p) { new (p) D(); }
