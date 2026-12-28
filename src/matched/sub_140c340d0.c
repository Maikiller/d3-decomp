typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
extern "C" void sub_140c2c510();
extern "C" void sub_140c31d80();
extern "C" void sub_140c31d90();
extern "C" void sub_140c49c90(void*, void*, void (*)(), void (*)(), void (*)());
extern "C" void sub_140c340d0(void* a, void* b) { sub_140c49c90(a, b, sub_140c31d90, sub_140c31d80, sub_140c2c510); }
