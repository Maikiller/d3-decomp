typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
extern "C" void sub_140f26790();
extern "C" char g_141089280[], g_141089298[];
extern "C" u64 g_141872848, g_141872818, g_141872820;
extern "C" void sub_140ae0e50(void*, void*);
extern "C" void sub_140ad11c0(void*);
struct R { u64 a, b; };
struct C {
  void* volatile vt; void (*fn)(); bool b;
  __forceinline C(void (*f)()) { vt = g_141089280; vt = g_141089298; fn = f; b = 0; }
  __forceinline ~C() { sub_140ad11c0(this); }
};
extern "C" R* sub_140f25660(void* self, R* out) {
  if (*(volatile u64*)&g_141872848 != 0x2) {
    C c(sub_140f26790);
    sub_140ae0e50(&g_141872848, &c);
  }
  out->a = g_141872818;
  out->b = g_141872820;
  return out;
}
