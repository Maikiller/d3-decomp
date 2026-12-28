typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define P(o,t) (*(t*)((char*)p+(o)))
void sub_1403c7860(char*p,int*o){int v=P(0xc4,int); if(v!=-1) *o=v; else *o=*P(0xb0,int*);}
