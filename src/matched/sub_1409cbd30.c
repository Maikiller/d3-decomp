#include <string.h>
extern "C" char g_1410892b0[], g_141089318[], g_14113dcb8[];
extern "C" void sub_1403ed140(void*);
extern "C" void sub_1409d9b90(void*);
inline void* operator new(size_t, void* p) { return p; }
struct M { M() { sub_1403ed140(this); } ~M(); char d; };
struct B { void* vt; __forceinline B() { *(void* volatile*)this = g_1410892b0; *(void* volatile*)this = g_141089318; *(void* volatile*)this = g_14113dcb8; } };
struct D : B { M m; D(); };
D::D() {
    *(__int64*)((char*)this + 0x20) = 0;
    *(__int64*)((char*)this + 0x28) = 0;
    *(int*)((char*)this + 0x30) = 0;
    *(__int64*)((char*)this + 0x38) = 0;
    *(__int64*)((char*)this + 0x40) = 0;
    *(int*)((char*)this + 0x48) = 0;
    sub_1409d9b90(this);
}
void sub_1409cbd30(D* p) { new (p) D(); }
