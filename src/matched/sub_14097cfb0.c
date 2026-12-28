typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
extern "C" char g_141131698[];
extern "C" void sub_140982cc0(void*);
extern "C" void sub_14056ae80(void*);
extern "C" void sub_140af5fe0(void*);
extern "C" void sub_140af6cf0(void*);
struct B { void* vt; __forceinline ~B() { sub_140af5fe0(this); } };
struct M0 { char p[0x28 - 0x8]; __forceinline ~M0() { sub_140af6cf0(this); } };
struct M1 { char p[1]; __forceinline ~M1() { sub_14056ae80(this); } };
struct D : B { M0 m0; M1 m1; ~D(); };
D::~D() {
  vt = g_141131698;
  sub_140982cc0(this);
}
void sub_14097cfb0(D* p) { p->~D(); }
