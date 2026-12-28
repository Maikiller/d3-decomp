typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
char sub_140c23d40(u64 v,u32 n){ u32 c=0; u64 q=v/5; if((u32)v==(u32)q*5){ do{ v=q; c++; q=v/5; }while((u32)v==(u32)q*5); } return c>=n; }
