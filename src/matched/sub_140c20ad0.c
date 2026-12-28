typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
u32 sub_140c20ad0(u32 *s){ u32 o=*s,x=o; x^=x<<13; x^=x>>17; x^=x<<5; *s=x; return x+o; }
