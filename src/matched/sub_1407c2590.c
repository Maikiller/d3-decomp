/* 0x1407c2590 */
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
void sub_1407c2590(char*p){Q(p,0x10)=0;Q(p,0x18)=0;Q(p,0x20)=0;VW(p,0x38)=0x100;Q(p,0x28)=0;Q(p,0x30)=0;}
