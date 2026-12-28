#include <string.h>
extern "C" char g_1410892b0[], g_141089318[], g_1410ddb58[];
extern "C" void sub_1403ed140(void*);
extern "C" void sub_1408b7e70(void*);
inline void* operator new(size_t, void* p) { return p; }
struct M { M() { sub_1403ed140(this); } ~M(); char d; };
struct B { void* vt; __forceinline B() { *(void* volatile*)this = g_1410892b0; *(void* volatile*)this = g_141089318; *(void* volatile*)this = g_1410ddb58; } };
struct D : B { M m; D(); };
D::D() {
    *(__int64*)((char*)this + 0x18) = 0;
    *(__int64*)((char*)this + 0x20) = 0;
    *(int*)((char*)this + 0x28) = 0;
    *(__int64*)((char*)this + 0x30) = 0;
    *(__int64*)((char*)this + 0x38) = 0;
    *(int*)((char*)this + 0x40) = 0;
    sub_1408b7e70(this);
}
void sub_1408b4c20(D* p) { new (p) D(); }
