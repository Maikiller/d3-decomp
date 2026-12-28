typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
extern "C" void sub_14057bb70(void*);
struct T { char d[0x1d0]; __forceinline ~T() { sub_14057bb70(this); } };
struct P { void* o; T sub_140b2e080(void*); };
extern "C" void sub_140b2f390(P* p, void* a) {
  T t = p->sub_140b2e080(a);
  void* o = p->o;
  (*(void (**)(void*, T*))(*(char**)o + 0x28))(o, &t);
}
