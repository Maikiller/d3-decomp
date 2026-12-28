typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define P(o,t) (*(t*)((char*)p+(o)))
int sub_140429900(char*p){char*a=P(0x1c8,char*); int r=0; if(a) r=*(u64*)(a+0x198)!=0; return r;}
