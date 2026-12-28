typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
void sub_140cb1950(u8*c){int i;for(i=0;i<16;i++){((u64*)(c+0x29c))[i]=0;((u64*)(c+0x21c))[i]=0;((u64*)(c+0x39c))[i]=0;((u64*)(c+0x31c))[i]=0;}}
