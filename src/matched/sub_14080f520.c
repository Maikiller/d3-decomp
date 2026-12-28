#include <string.h>
extern "C" char g_1410892b0[], g_141089318[], g_1410bfd28[];
extern "C" void sub_1403ed140(void*);
extern "C" void sub_140827ec0(void*);
extern "C" void sub_14081b8a0(void*, void*);
inline void* operator new(size_t, void* p) { return p; }
struct M { M() { sub_1403ed140(this); } ~M(); char d; };
struct B { void* vt; __forceinline B() { *(void* volatile*)this = g_1410892b0; *(void* volatile*)this = g_141089318; *(void* volatile*)this = g_1410bfd28; } };
struct D : B { M m; D(void*); };
D::D(void* from) {
    *(__int64*)((char*)this + 0x20) = 0;
    *(__int64*)((char*)this + 0x28) = 0;
    *(int*)((char*)this + 0x30) = 0;
    sub_140827ec0(this);
    sub_14081b8a0(this, from);
}
void sub_14080f520(D* p, void* from) { new (p) D(from); }
