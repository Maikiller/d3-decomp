typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
__forceinline bool has_bit1(u32 h) { return (h >> 1) & 1; }
extern "C" char* g_141801140;
extern "C" bool sub_1408d9be0(char* p) {
  u32 h = *(u32*)(p + 0x10);
  if ((h & 0x3) == 0x3) {
    if (has_bit1(h)) {
      void* m = *(void**)(p + 0x20);
      if (!m) m = *(void**)(g_141801140 + 0x20);
      return (*(char (**)(void*))(*(char**)m + 0x20))(m) != 0;
    }
    return true;
  }
  return false;
}
