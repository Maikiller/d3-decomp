typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
extern "C" char g_1410892b0[], g_141089318[], g_1410c0a48[];
extern "C" void sub_1403ed140(void*);
extern "C" void sub_140827e80(void*);
struct M { M() { sub_1403ed140(this); } ~M(); char d; };
struct B { void* vt; __forceinline B() { *(void* volatile*)this = g_1410892b0; *(void* volatile*)this = g_141089318; *(void* volatile*)this = g_1410c0a48; } };
struct D : B { M m; D(); };
D::D() {
  *(u64*)((char*)this + 0x28) = 0;
  *(u64*)((char*)this + 0x30) = 0;
  sub_140827e80(this);
}
inline void* operator new(size_t, void* p) { return p; }
void sub_14080f270(D* p) { new (p) D(); }
