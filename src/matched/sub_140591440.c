typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
extern "C" void sub_140594fd0(void*);
extern "C" void sub_1401f8c60(void*);
struct M { char d; __forceinline ~M() { sub_1401f8c60(this); } };
struct H { char* p; int n; __forceinline void reset() { n = 0; *(char* volatile*)&p = (char*)this + 0xc; }
 __forceinline ~H() { reset(); *(char* volatile*)&p = 0; } };
struct J { H h; __forceinline ~J() {} };
struct A { J j; __forceinline ~A() {} };
struct D { char d0[0x10]; A a; char pad[0x1020 - 0x10 - sizeof(A)]; M m; ~D(); };
D::~D() { sub_140594fd0(this); }
void sub_140591440(D* p) { p->~D(); }
