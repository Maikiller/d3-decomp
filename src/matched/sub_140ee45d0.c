#include <string.h>
extern "C" char g_1410892b0[], g_141089318[], g_14120f188[];
extern "C" void sub_1403ed140(void*);
extern "C" void sub_140eed230(void*);
inline void* operator new(size_t, void* p) { return p; }
struct M { M() { sub_1403ed140(this); } ~M(); char d; };
struct B { void* vt; __forceinline B() { *(void* volatile*)this = g_1410892b0; *(void* volatile*)this = g_141089318; *(void* volatile*)this = g_14120f188; } };
struct D : B { M m; D(); };
D::D() {
    *(__int64*)((char*)this + 0x20) = 0;
    *(__int64*)((char*)this + 0x28) = 0;
    *(int*)((char*)this + 0x30) = 0;
    sub_140eed230(this);
}
void sub_140ee45d0(D* p) { new (p) D(); }
