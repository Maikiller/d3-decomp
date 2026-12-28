typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
void sub_140bd31a0(char *t,double d){AT(double,t,0x10)=d;AT(i64,t,8)=2000000000;}
