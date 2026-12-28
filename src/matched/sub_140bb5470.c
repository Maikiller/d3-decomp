typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
u8 sub_140bb5470(char *t){u8 *p=AT(u8*,t,0x10);u8 v=*p;AT(u8*,t,0x10)=p+1;return v;}
