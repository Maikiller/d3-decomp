typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
void sub_140ae2ce0(char* p, char* e){ for(;p!=e;p+=0x10){ F(u64,p,0)=0; F(u32,p,8)=0; } }
