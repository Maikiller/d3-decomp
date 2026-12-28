typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
extern "C" char g_1410c12b0[], g_14108b940[];
extern "C" void sub_1402ae450(void*);
struct sub_140ad10f0 {
  char d[0x40];
  sub_140ad10f0(int, const char*, int);
  __forceinline ~sub_140ad10f0() { sub_1402ae450(this); }
};
extern "C" sub_140ad10f0& sub_140ad1360(sub_140ad10f0&, const char*);
extern "C" void sub_140ad1230(void*, sub_140ad10f0&);
struct Fin { __forceinline void operator=(sub_140ad10f0& m) { sub_140ad1230(this, m); } };
extern "C" void sub_140af7270(void*, void*);
extern "C" void sub_1408165e0(char* t, char* from) {
  !(from == t) ? (void)0 : Fin() = sub_140ad1360(sub_140ad10f0(0x3, g_1410c12b0, 0x2bc1), g_14108b940);
  u32 h = *(u32*)(from + 0x10);
  if (h & 0xff) {
    if (h & 0x1) {
      u64 v = *(u64*)(from + 0x18);
      *(u32*)(t + 0x10) |= 0x1;
      *(u64*)(t + 0x18) = v;
    }
  }
  sub_140af7270(t + 0x8, from + 0x8);
}
