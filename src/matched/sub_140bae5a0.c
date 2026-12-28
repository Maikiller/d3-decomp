typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
typedef struct{float a[4];}W;void sub_140bae5a0(char *t,W *v,u8 b,u64 q,u32 i,u64 r){AT(W,t,0x20)=*v;AT(u8,t,0x44)=b;AT(u64,t,0x30)=q;AT(u64,t,0x38)=r;AT(u32,t,0x40)=i;}
char sub_140bae5c0(char *t){return AT(u32,t,0x1c)!=0;}
