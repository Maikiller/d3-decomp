typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
extern "C" void sub_1407909f0(void*);
extern "C" void sub_140af70a0(void*);
extern "C" void sub_140790e00(char* p) {
  u32 h = *(u32*)(p + 0x10);
  if (h & 0x3) {
    if (h & 0x1) {
      void* q = *(void**)(p + 0x18);
      if (q) sub_1407909f0(q);
    }
    *(u64*)(p + 0x20) = 0x0;
  }
  memset(p + 0x10, 0, 4);
  u64* s = (u64*)(p + 0x8);
  if (*s) sub_140af70a0(s);
}
