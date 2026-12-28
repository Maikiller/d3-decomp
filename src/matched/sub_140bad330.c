typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
void sub_140bad330(void *u,char *s,i64 *now){i64 r=AT(i64,s,0x80);if(r){i64 d=*now-AT(i64,s,0x70);d=r<d?r:d;r-=d;AT(i64,s,0x80)=r;if(r<=0){AT(i64,s,0x80)=0;AT(u32,s,0x90)=0;}else AT(i64,s,0x70)=*now;}}
