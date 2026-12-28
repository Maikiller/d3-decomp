typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct{s64 sec; int us;} TV;
s64 sub_140c372a0(TV *a,TV *b){ s64 d=a->sec-b->sec;
 if(d>=0x20c49ba5e353f7i64) return 0x7fffffffffffffffi64;
 if(d<=-0x20c49ba5e353f7i64) return (-0x7fffffffffffffffi64-1);
 return d*1000+(a->us-b->us+999)/1000; }
