typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
__forceinline bool has_bit1(u32 h) { return (h >> 1) & 1; }
extern "C" char* g_141808ef8;
extern "C" int sub_1408ab750(void*);
extern "C" int sub_140af83c0(int);
extern "C" int sub_140b01e10(void*);
extern "C" int sub_140985c60(char* p) {
  int total = 0;
  u32 h = *(u32*)(p + 0x10);
  if (h & 0xff) {
    if (h & 0x1) {
      void* m = *(void**)(p + 0x18);
      if (!m) m = *(void**)(g_141808ef8 + 0x18);
      int n = sub_1408ab750(m);
      total = 1 + n + ((u32)n < 0x80 ? 0x1 : sub_140af83c0(n));
    }
    if (has_bit1(*(u32*)(p + 0x10))) total += 0x2;
  }
  char** u = (char**)(p + 0x8);
  if (*u && *(u64*)(*u + 0x8) != 0x0) total += sub_140b01e10(u);
  *(int*)(p + 0x14) = total;
  return total;
}
