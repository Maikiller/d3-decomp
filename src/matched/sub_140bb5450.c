typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
u16 sub_140bb5450(char *t){u16 *p=AT(u16*,t,0x10);u16 v=*p;AT(u16*,t,0x10)=p+1;return v;}
u32 sub_140bb5460(char *t){u32 *p=AT(u32*,t,0x10);u32 v=*p;AT(u32*,t,0x10)=p+1;return v;}

