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
extern "C" char* g_14180a318;
extern "C" void sub_140aa3210(char* p) {
  kill(*(char**)(p + 0x38), g_14180aec8);
  kill(*(char**)(p + 0x48), g_14180aec8);
  if (p != g_14180a318) {
    void* o = *(void**)(p + 0xa8);
    if (o) (**(void (***)(void*, int))o)(o, 0x1);
  }
}
