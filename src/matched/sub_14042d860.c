typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
extern "C" void sub_140174030(void*, void*);
extern "C" void sub_140173530(void*);
struct M { char d; __forceinline ~M() { sub_140173530(this); } };
struct L { char d[0x20]; M m; ~L(); };
L::~L() {
  char* t = (char*)this;
  while (*(int*)(t + 0x10) != 0x0) {
    char* n = *(char**)t;
    char* x = *(char**)(n + 0x418);
    *(char**)t = x;
    if (!x) *(u64*)(t + 0x8) = 0; else *(u64*)(x + 0x410) = 0;
    --*(int*)(t + 0x10);
    sub_140174030(*(void**)(t + 0x18), n);
  }
}
void sub_14042d860(L* p) { p->~L(); }
