typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
extern "C" void sub_14064c610(void*);
extern "C" void sub_140af70a0(void*);
extern "C" void sub_140791c40(char* p) {
  sub_14064c610(p + 0x18);
  memset(p + 0x10, 0, 4);
  u64* s = (u64*)(p + 0x8);
  if (*s) sub_140af70a0(s);
}
