typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
u8*sub_140d3c860(u8*c,int i){if(F(int,c,8)){if(i<0){if(F(int,c,0x80)>=3)return F(u8*,c,0x70)+((s64)F(int,c,0x88)<<5);}else{if(i>=F(int,c,0x40))return 0;return F(u8*,c,0x70)+((s64)i<<5);}}return F(u8*,c,0x70);}
