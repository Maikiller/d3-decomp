typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
int sub_140bc8010(u32 n){if(n<=0x100)return 8;if(n<=0x200)return 9;if(n<=0x400)return 10;if(n<=0x800)return 11;if(n<=0x1000)return 12;if(n<=0x2000)return 13;return (n>0x4000)+14;}
