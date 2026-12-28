typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
extern "C" char g_1410892b0[], g_141089318[], g_1410c8000[];
extern "C" void sub_1403ed140(void*);
extern "C" void sub_140751cd0(void*);
struct M { M() { sub_1403ed140(this); } ~M(); char d; };
struct B { void* vt; __forceinline B() { *(void* volatile*)this = g_1410892b0; *(void* volatile*)this = g_141089318; *(void* volatile*)this = g_1410c8000; } };
struct D : B { M m; D(); };
D::D() {
  *(u64*)((char*)this + 0x18) = 0;
  *(u64*)((char*)this + 0x20) = 0;
  sub_140751cd0(this);
}
inline void* operator new(size_t, void* p) { return p; }
void sub_140851740(D* p) { new (p) D(); }
