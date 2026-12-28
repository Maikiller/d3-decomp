typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define I(p,o) (*(int*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
typedef struct{int cap,n;double*d;double avg;}S;
extern "C" void sub_140165a80(S*s,double*v){double sum=0; int c,i; s->d[s->n%s->cap]=*v; s->n++; {const int&a=s->n; const int&b=s->cap; const int&r=a<=b?a:b; c=r;} for(i=0;i<c;i++) sum+=s->d[i]; s->avg=sum/c;}
