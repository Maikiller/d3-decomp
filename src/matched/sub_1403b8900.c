typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define P(o,t) (*(t*)((char*)p+(o)))
int sub_1403b8900(u32 v,u32 n,u32*a){u32 i; for(i=0;i<n;i++) if(v==a[i]) return 1; return 0;}
