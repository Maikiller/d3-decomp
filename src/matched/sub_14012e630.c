typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
extern "C" __declspec(nothrow) void sub_140175470(void*, u64);
#define FREE sub_140175470
extern "C" void sub_14013d650(void*);
struct A { void* p; ~A(); };
A::~A() { sub_14013d650(this); void* x = p; p = 0; FREE(x, 0x10); }
