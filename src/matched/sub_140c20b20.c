typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
extern "C" __declspec(dllimport) void g_140fc2100(void*);
extern "C" void sub_140c20b20(char* p) {
  void* h = *(void**)(p + 0x8);
  if (h) {
    g_140fc2100(h);
    *(u64*)(p + 0x8) = 0x0;
  }
}
