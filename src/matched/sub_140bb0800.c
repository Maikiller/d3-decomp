typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
#pragma code_seg(".aux")
#include <xmmintrin.h>
struct V{float f[4];};
struct O { V v; bool h; __forceinline O(const V &s) : v(s), h(true) {} ~O(); };
#pragma code_seg()
O sub_140bb0800(const V *s){return O(*s);}
