#include <string.h>
#include <xmmintrin.h>
typedef unsigned long long u64; typedef unsigned u32;
struct A{u32 count; u32 used;}; struct __declspec(align(16)) H{u32 magic; u32 off; u32 size; u32 magic2;};
H* f(void* u,A* a,u32 n){ a->count++; H* h=(H*)((char*)a+16+a->used); memset(h,0,16); memset(&h->off,0,8); h->magic=0xbaadf00d; h->magic2=0x600df00d; h->off=a->used; a->used+=n; return h; }