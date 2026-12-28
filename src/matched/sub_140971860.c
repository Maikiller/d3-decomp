#include <string.h>
extern "C" char g_1410892b0[], g_141089318[], g_141130438[];
extern "C" void sub_1403ed140(void*);
extern "C" void sub_14097aaa0(void*);
inline void* operator new(size_t, void* p) { return p; }
struct M { M() { sub_1403ed140(this); } ~M(); char d; };
struct B { void* vt; __forceinline B() { *(void* volatile*)this = g_1410892b0; *(void* volatile*)this = g_141089318; *(void* volatile*)this = g_141130438; } };
struct D : B { M m; D(); };
D::D() {
    *(__int64*)((char*)this + 0x20) = 0;
    *(__int64*)((char*)this + 0x28) = 0;
    *(int*)((char*)this + 0x30) = 0;
    *(__int64*)((char*)this + 0x38) = 0;
    *(__int64*)((char*)this + 0x40) = 0;
    *(int*)((char*)this + 0x48) = 0;
    sub_14097aaa0(this);
}
void sub_140971860(D* p) { new (p) D(); }
