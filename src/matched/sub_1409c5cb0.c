typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
extern "C" void sub_1409c5810(void*);
extern "C" void* sub_140175460(u64);
struct sub_1409bff40 {
  char d[0x20];
  sub_1409bff40();
  __forceinline void* operator new(size_t n) { return sub_140175460(n); }
};
extern "C" void* sub_1409c5cb0(char* p) {
  if (*(int*)(p + 0x20) != 0x6) {
  sub_1409c5810(p);
  *(int*)(p + 0x20) = 0x6;
  return *(sub_1409bff40**)(p + 0x18) = new sub_1409bff40;
  }
  return *(void**)(p + 0x18);
}
