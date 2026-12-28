typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
extern "C" void sub_14012e890(void*);
extern "C" void sub_140175470(void*, u64);
struct P { char* x; __forceinline ~P() { if (x) sub_140175470(x, 0x50); } };
struct D { u64 a; P p; ~D(); };
D::~D() { if (p.x) sub_14012e890(p.x + 0x20); }
void sub_14012e280(D* p) { p->~D(); }
