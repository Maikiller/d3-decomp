// sub_140c49de0 (44 bytes) EXACT flags: /O2 /TP /GS- /Zc:inline
typedef unsigned u32; typedef unsigned long long u64; typedef unsigned char u8; typedef long long i64; typedef unsigned short u16;
static __forceinline u64 h(const char *p, u64 n){ u64 r=0x1505; for(const char *e=p+n; p<e; ++p) r = (r*0x21) ^ (i64)*p; return r; }
u64 f(const char *p, u64 n, u64 m){ return h(p,n) % m; }
