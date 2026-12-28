#include <string.h>
extern "C" char g_1410892b0[], g_141089318[], g_141137dc8[];
extern "C" void sub_1403ed140(void*);
extern "C" void sub_1409a6310(void*);
extern "C" void sub_1409a5500(void*, void*);
inline void* operator new(size_t, void* p) { return p; }
struct M { M() { sub_1403ed140(this); } ~M(); char d; };
struct B { void* vt; __forceinline B() { *(void* volatile*)this = g_1410892b0; *(void* volatile*)this = g_141089318; *(void* volatile*)this = g_141137dc8; } };
struct D : B { M m; D(void*); };
D::D(void* from) {
    *(__int64*)((char*)this + 0x30) = 0;
    *(__int64*)((char*)this + 0x38) = 0;
    *(int*)((char*)this + 0x40) = 0;
    sub_1409a6310(this);
    sub_1409a5500(this, from);
}
void sub_1409a4ac0(D* p, void* from) { new (p) D(from); }
