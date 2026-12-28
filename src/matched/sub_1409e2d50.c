typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
extern "C" void sub_1409e3a60();
extern "C" char g_141089280[], g_141089298[];
extern "C" u64 g_141809f08, g_141809ee8, g_141809ef0;
extern "C" void sub_140ae0e50(void*, void*);
extern "C" void sub_140ad11c0(void*);
struct R { u64 a, b; };
struct C {
  void* volatile vt; void (*fn)(); bool b;
  __forceinline C(void (*f)()) { vt = g_141089280; vt = g_141089298; fn = f; b = 0; }
  __forceinline ~C() { sub_140ad11c0(this); }
};
extern "C" R* sub_1409e2d50(void* self, R* out) {
  if (*(volatile u64*)&g_141809f08 != 0x2) {
    C c(sub_1409e3a60);
    sub_140ae0e50(&g_141809f08, &c);
  }
  out->a = g_141809ee8;
  out->b = g_141809ef0;
  return out;
}
