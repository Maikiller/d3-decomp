typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
struct S { void* a; void* c; int d; };
extern "C" void sub_140c0f3b0();
extern "C" void sub_140c10500(void*, void*, void (*)(), S*);
extern "C" void sub_140c10790(void* a, void* b, void* c, int d) {
  S s;
  s.c = c; s.d = d; s.a = a;
  sub_140c10500(a, b, sub_140c0f3b0, &s);
}
