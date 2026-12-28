typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
struct It { char* p; char d[0x10]; };
extern "C" void sub_1403e3d70(void*, It*, void*);
extern "C" char* sub_140529b50(char* p, void* k) {
  It r;
  sub_1403e3d70(p + 0x30, &r, k);
  return r.p ? r.p + 0x10 : 0;
}
