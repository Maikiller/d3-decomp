typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
extern "C" void sub_140c4afe0();
extern "C" void sub_140c49e10();
extern "C" void sub_140c49de0();
extern "C" void sub_140c49c90(void*, void*, void (*)(), void (*)(), void (*)());
extern "C" void sub_140c4a1e0(void* a, void* b) { sub_140c49c90(a, b, sub_140c49de0, sub_140c49e10, sub_140c4afe0); }
