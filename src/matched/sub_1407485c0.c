typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
extern "C" char g_14109c3a8[];
extern "C" void sub_140751f10(void*);
extern "C" void sub_14056ae80(void*);
extern "C" void sub_14071ec60(void*);
extern "C" void sub_140af5fe0(void*);
extern "C" void sub_140af6cf0(void*);
struct B { void* vt; __forceinline ~B() { sub_140af5fe0(this); } };
struct M0 { char p[0x20 - 0x8]; __forceinline ~M0() { sub_140af6cf0(this); } };
struct M1 { char p[0x60 - 0x20]; __forceinline ~M1() { sub_14071ec60(this); } };
struct M2 { char p[0xa8 - 0x60]; __forceinline ~M2() { sub_14056ae80(this); } };
struct M3 { char p[0xd0 - 0xa8]; __forceinline ~M3() { sub_14071ec60(this); } };
struct M4 { char p[1]; __forceinline ~M4() { sub_14056ae80(this); } };
struct D : B { M0 m0; M1 m1; M2 m2; M3 m3; M4 m4; ~D(); };
D::~D() {
  vt = g_14109c3a8;
  sub_140751f10(this);
}
void sub_1407485c0(D* p) { p->~D(); }
