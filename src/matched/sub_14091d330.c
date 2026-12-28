/* 0x14091d330 */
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
typedef unsigned short W16;u64 sub_14091d330(W16*h,u64 size,W16*set,u64 pos,u64 cnt){if(pos<=size){if(!cnt)return pos;if(pos+cnt<=size){u64 p=pos,e=pos+cnt;for(;e<=size;p++,e++){u64 i;for(i=0;;i++){if(i>=cnt)return p;if(h[p+i]!=set[i])break;}}}}return (u64)-1;}
