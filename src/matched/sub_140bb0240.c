typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
char _InterlockedCompareExchange8(char volatile*,char,char);
#pragma intrinsic(_InterlockedCompareExchange8)
char sub_140bb0240(char *t,char *e,char *d){char x=*e;char o=_InterlockedCompareExchange8(t,*d,x);if(o!=x){*e=o;return 0;}return 1;}
