typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
extern "C" int sub_140be8c20(void*);
extern "C" void sub_140b98010(int);
extern "C" void sub_140bc5760(char* p) { sub_140b98010(sub_140be8c20(*(void**)(p + 0x10))); }
