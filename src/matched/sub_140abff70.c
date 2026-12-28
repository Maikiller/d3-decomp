typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define D(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
#define F(p,o) (*(float*)((char*)(p)+(o)))
typedef struct{char p0[0x7c];int a,b,d;char p1[0xe0-0x88];u64 n;double avg,mn,mx;}S;
void sub_140abff70(S *s,i64 v,int c)
{
 double x=(double)v;
 s->n++;
 s->avg+=((double)v-s->avg)/(double)s->n;
 if(s->n==1){ s->mn=x; s->mx=x; }
 else { s->mn=s->mn<x?s->mn:x; s->mx=s->mx>x?s->mx:x; }
 if(v>1000) s->a+=c;
 if(v>5000) s->b+=c;
 if(v>10000) s->d+=c;
}
