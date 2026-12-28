typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
typedef struct{char p[0x20];u64 a;u32 b;u32 p1;u16 c;u64 d;char p2[0x10];}E;
void sub_140bb6fb0(E *a,u32 n){E *p=a,*e=a+n;while(p<e){p->a=0;p->b=0;p->c=0;p->d=0;p++;}}
