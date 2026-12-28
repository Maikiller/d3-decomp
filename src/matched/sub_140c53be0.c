typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
s64 sub_140c53be0(s64 c,s64 freq){ if(freq<1) return c*1000000;
 if(c<0x8637bd05af6i64) return c*1000000/freq;
 if(freq>=1000000) return c/(s64)((u64)freq/1000000);
 return 0x7fffffffffffffffi64; }
