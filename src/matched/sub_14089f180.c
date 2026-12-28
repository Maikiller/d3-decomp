typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
extern "C" void sub_14089f700();
extern "C" char g_141089280[], g_141089298[];
extern "C" u64 g_1417c43d0, g_1417c43c0, g_1417c43c8;
extern "C" void sub_140ae0e50(void*, void*);
extern "C" void sub_140ad11c0(void*);
struct R { u64 a, b; };
struct C {
  void* volatile vt; void (*fn)(); bool b;
  __forceinline C(void (*f)()) { vt = g_141089280; vt = g_141089298; fn = f; b = 0; }
  __forceinline ~C() { sub_140ad11c0(this); }
};
extern "C" R* sub_14089f180(void* self, R* out) {
  if (*(volatile u64*)&g_1417c43d0 != 0x2) {
    C c(sub_14089f700);
    sub_140ae0e50(&g_1417c43d0, &c);
  }
  out->a = g_1417c43c0;
  out->b = g_1417c43c8;
  return out;
}
