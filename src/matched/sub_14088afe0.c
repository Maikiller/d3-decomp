#include <string.h>
extern "C" char g_1410892b0[], g_141089318[], g_1410d6fd8[];
extern "C" void sub_1403ed140(void*);
extern "C" void sub_14089a060(void*);
extern "C" void sub_140891500(void*, void*);
inline void* operator new(size_t, void* p) { return p; }
struct M { M() { sub_1403ed140(this); } ~M(); char d; };
struct B { void* vt; __forceinline B() { *(void* volatile*)this = g_1410892b0; *(void* volatile*)this = g_141089318; *(void* volatile*)this = g_1410d6fd8; } };
struct D : B { M m; D(void*); };
D::D(void* from) {
    *(__int64*)((char*)this + 0x48) = 0;
    *(__int64*)((char*)this + 0x50) = 0;
    sub_14089a060(this);
    sub_140891500(this, from);
}
void sub_14088afe0(D* p, void* from) { new (p) D(from); }
