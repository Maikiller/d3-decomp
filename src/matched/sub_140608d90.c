extern "C" void sub_14056ae80(void *);
extern "C" void sub_1409356b0(void *);
struct S { char d[0x28]; __forceinline ~S() { sub_1409356b0(this); } };
struct M { char d[0x18]; __forceinline ~M() { sub_14056ae80(this); } };
struct E { S s; M m; };
inline void destroy(E *p) { p->~E(); }
extern "C" void sub_140608d90(E *f, E *l)
{
    for (; f != l; ++f)
        f->~E();
}
