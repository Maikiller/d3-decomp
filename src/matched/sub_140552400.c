typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
struct K { void* a; void* b; };
extern "C" void* sub_1401f7cd0(void*, K*);
extern "C" void* sub_14010e1b0(void*, K*);
extern "C" void sub_140552360(void*, void*, void*, void*, void*);
extern "C" void sub_140552400(char* p, void* x, void* y) {
  K k;
  k.b = x;
  k.a = y;
  sub_140552360(*(void**)p, sub_14010e1b0(p + 0x20, &k), sub_14010e1b0(p + 0x18, &k), sub_14010e1b0(p + 0x10, &k), sub_1401f7cd0(p + 0x8, &k));
}
