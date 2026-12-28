typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define P(o,t) (*(t*)((char*)p+(o)))
void sub_1403c0f50(char*p){void(*f)(void*)=P(0xcb8,void*); if(f) f(p+0x30);}
