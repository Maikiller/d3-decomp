typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
extern "C" int sub_140be7e60(void*);
extern "C" void sub_140b98010(int);
extern "C" void sub_140b96430(char* p) { sub_140b98010(sub_140be7e60(*(void**)(p + 0x38))); }
