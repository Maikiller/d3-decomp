typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
extern "C" void sub_140abfde0(void*, void*);
struct Fn { void* x; Fn() {} };
Fn sub_140a9c510(char* a, char* b, Fn f) { for (; a != b; a += 0x100) sub_140abfde0(a, f.x); return f; }
