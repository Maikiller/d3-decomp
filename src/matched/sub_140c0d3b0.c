typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
typedef struct { u32 a; u32 k; } E; E** sub_140c0d3b0(E** x, E** y, E** z){ u32 a=(*x)->k,b=(*y)->k,c=(*z)->k; if(a > b){ if(b > c) return y; else if(a > c) return z; else return x; } else if(a > c) return x; else if(b > c) return z; else return y; }
