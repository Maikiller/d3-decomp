typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
typedef void (*FN)(void*,void*,void*);
void sub_140b7cc90(char* a, u8 v){ FN f=F(FN,a,0x20); F(u8,a,0x30)=v; F(u8,a,0x31)=0; if(f) f(F(void*,a,0x28),F(void*,a,0x10),F(void*,a,0x18)); }
