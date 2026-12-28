typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
void sub_140cdd600(u8*c){int i;for(i=0;i<8;i++){((u64*)(c+0x288))[i]=0;((u64*)(c+0x2c8))[i]=0;((u64*)(c+0x308))[i]=0;((u64*)(c+0x348))[i]=0;}c[0x22c]=1;}
