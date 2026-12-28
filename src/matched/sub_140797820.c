typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
__forceinline bool has_bit1(u32 h) { return (h >> 1) & 1; }
extern "C" char* g_14178f428;
extern "C" bool sub_140797820(char* p) {
  u32 h = *(u32*)(p + 0x10);
  if ((h & 0x1f) == 0x1f) {
    if (has_bit1(h)) {
      void* m = *(void**)(p + 0x20);
      if (!m) m = *(void**)(g_14178f428 + 0x20);
      return (*(char (**)(void*))(*(char**)m + 0x20))(m) != 0;
    }
    return true;
  }
  return false;
}
