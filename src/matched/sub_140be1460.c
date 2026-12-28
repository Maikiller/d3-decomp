typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
u64 sub_140be1460(char *t){u64 v=AT(u64,t,0x148);AT(u64,t,0x148)=0;return v;}
