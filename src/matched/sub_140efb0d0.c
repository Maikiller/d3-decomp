typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
extern "C" void sub_140efacd0(void*);
extern "C" void* sub_140175460(u64);
struct sub_140ef5b20 {
  char d[0x28];
  sub_140ef5b20();
  __forceinline void* operator new(size_t n) { return sub_140175460(n); }
};
extern "C" void* sub_140efb0d0(char* p) {
  if (*(int*)(p + 0x28) != 0xb) {
  sub_140efacd0(p);
  *(int*)(p + 0x28) = 0xb;
  return *(sub_140ef5b20**)(p + 0x20) = new sub_140ef5b20;
  }
  return *(void**)(p + 0x20);
}
