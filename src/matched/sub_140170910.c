typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define I(p,o) (*(int*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
typedef struct A A; struct A{int(*f)(A*,u64,u32,u32*);};
void sub_140170910(char*p){u32 n,got; if(I(p,0x50)||I(p,0x80)) return;
 { u64 cur=(u32)(D(p,0x10)-D(p,8))+Q(p,0); n=D(p,0x54)-(u32)cur+D(p,0x40);
 while(n){ A*a=(A*)P(p,0x48); u32 used; if((I(p,0x80)=a->f(a,cur,n,&got))!=0) return; if(!got){I(p,0x50)=1;return;} D(p,0x10)+=got; used=D(p,0x10)-D(p,8); if(used>D(p,0x5c)) return; cur=used+Q(p,0); n=D(p,0x54)-(u32)cur; n+=D(p,0x40); } } }
