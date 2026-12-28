typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
extern "C" void sub_1409da230(void*);
extern "C" void* sub_140175460(u64);
struct sub_1409cbd30 {
  char d[0x58];
  sub_1409cbd30();
  __forceinline void* operator new(size_t n) { return sub_140175460(n); }
};
extern "C" void* sub_1409da6e0(char* p) {
  if (*(int*)(p + 0x90) != 0x6e) {
  sub_1409da230(p);
  *(int*)(p + 0x90) = 0x6e;
  return *(sub_1409cbd30**)(p + 0x88) = new sub_1409cbd30;
  }
  return *(void**)(p + 0x88);
}
