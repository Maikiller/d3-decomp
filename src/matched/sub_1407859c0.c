#include <string.h>
extern "C" char g_1410892b0[], g_141089318[], g_1410b3030[];
extern "C" void sub_1403ed140(void*);
extern "C" void sub_1407c2aa0(void*);
extern "C" void sub_1407a4610(void*, void*);
inline void* operator new(size_t, void* p) { return p; }
struct M { M() { sub_1403ed140(this); } ~M(); char d; };
struct B { void* vt; __forceinline B() { *(void* volatile*)this = g_1410892b0; *(void* volatile*)this = g_141089318; *(void* volatile*)this = g_1410b3030; } };
struct D : B { M m; D(void*); };
D::D(void* from) {
    *(__int64*)((char*)this + 0x18) = 0;
    *(__int64*)((char*)this + 0x20) = 0;
    sub_1407c2aa0(this);
    sub_1407a4610(this, from);
}
void sub_1407859c0(D* p, void* from) { new (p) D(from); }
