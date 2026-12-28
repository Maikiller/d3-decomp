typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
extern "C" char g_140fd1dac[], g_141058bcc[];
extern "C" void* sub_1402f5130(void*, const void*);
extern "C" void* sub_140902d30(void* os, void** p) {
  return sub_1402f5130(sub_1402f5130(sub_1402f5130(sub_1402f5130(os, g_140fd1dac), p[0]), g_141058bcc), *(void**)((char*)p + 0x8));
}
