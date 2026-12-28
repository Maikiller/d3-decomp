typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
__forceinline bool has_bit1(u32 h) { return (h >> 1) & 1; }
extern "C" char* g_1417c4080;
extern "C" void sub_140af9460(int, void*, void*);
extern "C" void sub_140af9710(int, int, void*);
extern "C" void sub_140b04570(void*, void*);
extern "C" void sub_140897b80(char* p, void* out) {
  if (*(u8*)(p + 0x10) & 0x1) {
    void* m = *(void**)(p + 0x18);
    if (!m) m = *(void**)(g_1417c4080 + 0x18);
    sub_140af9460(0x1, m, out);
  }
  if (has_bit1(*(u32*)(p + 0x10))) sub_140af9710(0x2, *(int*)(p + 0x20), out);
  char** u = (char**)(p + 0x8);
  if (*u && *(u64*)(*u + 0x8) != 0x0) sub_140b04570(u, out);
}
