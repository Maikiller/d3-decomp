typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define P(o,t) (*(t*)((char*)p+(o)))
int sub_140429680(char*p){char*a=P(0x1c8,char*); if(a){char*b=*(char**)(a+0x178); if(b) return *(int*)(b+0xc);} return -1;}
