typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
extern "C" void sub_140175be0(void*);
extern "C" void sub_140175470(void*, u64);
extern "C" char* g_14180aec8;
__forceinline void kill(char* s, char* d) {
  if (s != d && s) {
    if (*(i64*)(s + 0x10) >= 0x0) sub_140175be0(*(void**)s);
    sub_140175470(s, 0x28);
  }
}
extern "C" char* g_141872988;
extern "C" void sub_140f2f6e0(char* p) {
  kill(*(char**)(p + 0x18), g_14180aec8);
  kill(*(char**)(p + 0x28), g_14180aec8);
  if (p != g_141872988) {
    void* o = *(void**)(p + 0x30);
    if (o) (**(void (***)(void*, int))o)(o, 0x1);
  }
}
