typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
extern "C" void* sub_140920bb0();
extern "C" void sub_140f3d820(int a, void* b, void* c) {
  void* o = sub_140920bb0();
  (*(void (**)(void*, u32, int, int, void*, void*))(*(char**)o + 0x18))(o, 0x62da0891, 0x1e, a, b, c);
}
