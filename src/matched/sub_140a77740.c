typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
extern "C" void sub_140c158d0(void*);
extern "C" void sub_140c15900(void*);
struct G { void* m; bool b;
  __forceinline G(void* x) : m(x), b(0x1) { sub_140c158d0(m); }
  __forceinline ~G() { sub_140c15900(m); } };
extern "C" void* sub_140a77740(char* p) {
  G g(p + 0x40);
  void* o = *(void**)(p + 0x58);
  return (*(void* (**)(void*))(*(char**)o + 0x88))(o);
}
