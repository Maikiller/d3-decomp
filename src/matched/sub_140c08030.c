typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
extern "C" void sub_140c07b60(void*, int);
struct A { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(void*); };
struct V { A* a; void* d; int n; int c; ~V(); };
V::~V() { sub_140c07b60(d, n); if (c >= 0) a->v7(d); }
