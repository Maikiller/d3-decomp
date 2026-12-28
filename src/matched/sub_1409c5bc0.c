typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
extern "C" void sub_1409c5880(void*);
extern "C" void* sub_140175460(u64);
struct sub_1409bfe40 {
  char d[0x20];
  sub_1409bfe40();
  __forceinline void* operator new(size_t n) { return sub_140175460(n); }
};
extern "C" void* sub_1409c5bc0(char* p) {
  if (*(int*)(p + 0x30) != 0x7) {
  sub_1409c5880(p);
  *(int*)(p + 0x30) = 0x7;
  return *(sub_1409bfe40**)(p + 0x28) = new sub_1409bfe40;
  }
  return *(void**)(p + 0x28);
}
