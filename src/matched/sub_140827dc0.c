typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
extern "C" void sub_140721b00(void*);
extern "C" u64 g_14180aec8;
extern "C" void sub_140827dc0(char* p) {
  sub_140721b00(p);
  *(int*)(p + 0x14) = 0;
  *(int*)(p + 0x20) = 0;
  *(u64*)(p + 0x18) = g_14180aec8;
  memset(p + 0x10, 0, 4);
}
