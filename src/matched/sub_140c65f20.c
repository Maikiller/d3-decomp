typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
extern "C" __declspec(dllimport) void g_141414840(void*);
extern "C" void sub_140c65f20(char* p) {
  void* h = *(void**)(p + 0x10);
  if (h) {
    g_141414840(h);
    *(u64*)(p + 0x10) = 0x0;
  }
}
