#include <string.h>
extern "C" char g_1410892b0[], g_141089318[], g_14111d940[];
extern "C" void sub_1403ed140(void*);
extern "C" void sub_1407c2880(void*);
inline void* operator new(size_t, void* p) { return p; }
struct M { M() { sub_1403ed140(this); } ~M(); char d; };
struct B { void* vt; __forceinline B() { *(void* volatile*)this = g_1410892b0; *(void* volatile*)this = g_141089318; *(void* volatile*)this = g_14111d940; } };
struct D : B { M m; D(); };
D::D() {
    *(__int64*)((char*)this + 0x20) = 0;
    *(__int64*)((char*)this + 0x28) = 0;
    *(int*)((char*)this + 0x30) = 0;
    sub_1407c2880(this);
}
void sub_1408ef940(D* p) { new (p) D(); }
