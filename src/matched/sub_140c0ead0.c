typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
typedef struct { u64 a; u8 b; } K;
static __forceinline u64 mix(u64 k){ k^=k>>33; k*=0xff51afd7ed558ccdULL; k^=k>>33; k*=0xc4ceb9fe1a85ec53ULL; k^=k>>33; return k; }
u64 sub_140c0ead0(void* t, K* k){ u64 s=mix(k->a); s^=mix(k->b)+0x9e3779b9+(s<<6)+(s>>2); return s; }
