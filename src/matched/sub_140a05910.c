/* 0x140a05910 */
typedef unsigned __int64 u64;typedef __int64 i64;typedef unsigned u32;typedef unsigned short u16;typedef unsigned char u8;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define B(p,o) (*(char*)((char*)(p)+(o)))
#define VQ(p,o) (*(volatile u64*)((char*)(p)+(o)))
#define VD(p,o) (*(volatile int*)((char*)(p)+(o)))
#define VB(p,o) (*(volatile char*)((char*)(p)+(o)))
#define VW(p,o) (*(volatile u16*)((char*)(p)+(o)))
char*sub_140a05910(char*d,int x,char*s){W(d,0)=0xff76;d[2]=(char)((x-D(s,0x30))>>8);d[3]=(char)(x-s[0x30]);W(d,4)=0;return d+6;}
