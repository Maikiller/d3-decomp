typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
extern "C" void sub_14094cca0(void*);
extern "C" void* sub_140175460(u64);
struct sub_140934b60 {
  char d[0x28];
  sub_140934b60();
  __forceinline void* operator new(size_t n) { return sub_140175460(n); }
};
extern "C" void* sub_14094d470(char* p) {
  if (*(int*)(p + 0x20) != 0x1) {
  sub_14094cca0(p);
  *(int*)(p + 0x20) = 0x1;
  return *(sub_140934b60**)(p + 0x18) = new sub_140934b60;
  }
  return *(void**)(p + 0x18);
}
