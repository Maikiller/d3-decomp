typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
extern "C" char g_141137088[];
extern "C" void sub_1409a3c40(void*);
extern "C" void sub_140af6cf0(void*);
extern "C" void sub_140af5fe0(void*);
extern "C" void sub_140ada3f0(void*);
struct B { void* vt; __forceinline ~B() { sub_140af5fe0(this); } };
struct M0 { char p[0x28 - 0x8]; __forceinline ~M0() { sub_140ada3f0(this); } };
struct M1 { char p[1]; __forceinline ~M1() { sub_140af6cf0(this); } };
struct D : B { M0 m0; M1 m1; ~D(); };
D::~D() {
  vt = g_141137088;
  sub_1409a3c40(this);
}
void sub_14099dc10(D* p) { p->~D(); }
