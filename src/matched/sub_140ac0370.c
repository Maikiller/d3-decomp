typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
extern "C" void sub_140adb4a0(void*);
extern "C" void sub_140af70a0(void*);
extern "C" void sub_140ac0370(char* p) {
  sub_140adb4a0(p + 0x8);
  memset(p + 0x30, 0, 4);
  u64* s = (u64*)(p + 0x28);
  if (*s) sub_140af70a0(s);
}
