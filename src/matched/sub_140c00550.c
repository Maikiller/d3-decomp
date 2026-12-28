typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
u32 sub_140c00550(u32 a, int t){ if(t==4) return (a+0xf)&~0xfu; return (a+0xfff)&~0xfffu; }
