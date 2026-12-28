typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
extern "C" void* sub_1405db520();
extern "C" char* sub_140116000(void*);
extern "C" void sub_1406d27c0(int a) {
  void* o = *(void**)(sub_140116000(sub_1405db520()) + 0xa00);
  if (o) (*(void (**)(void*, int))(*(char**)o + 0x10))(o, a);
}
