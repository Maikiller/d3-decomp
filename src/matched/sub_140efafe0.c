typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
extern "C" void sub_140efacd0(void*);
extern "C" void* sub_140175460(u64);
struct sub_140ef5980 {
  char d[0x28];
  sub_140ef5980();
  __forceinline void* operator new(size_t n) { return sub_140175460(n); }
};
extern "C" void* sub_140efafe0(char* p) {
  if (*(int*)(p + 0x28) != 0xc) {
  sub_140efacd0(p);
  *(int*)(p + 0x28) = 0xc;
  return *(sub_140ef5980**)(p + 0x20) = new sub_140ef5980;
  }
  return *(void**)(p + 0x20);
}
