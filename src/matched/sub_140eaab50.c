typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
extern "C" char* sub_140eab050(void*);
extern "C" void sub_140eab260(void*, int);
extern "C" void sub_140eaab50(void* p) {
  if (p) {
    if (*(int*)(sub_140eab050(p) + 0x4) != 0x0) sub_140eab260(p, 0x1);
  }
}
