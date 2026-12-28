typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
struct S{ char pad[0x30]; int a; int amax; int b; int bmax; };
X char* g_1416f5250; X char* sub_140172fc0(S*); X char* sub_1401757a0(i64,int,int,int);
X char* sub_1401fc8b0(int n){
  S* s=F(S*,F(char*,g_1416f5250,0xb08),0xe58);
  if(n<=0x28){
    char* r=sub_140172fc0(s);
    s->a++; s->amax = s->a>s->amax ? s->a : s->amax;
    *r=0; return r;
  }
  char* r=sub_1401757a0(n,4,0,0);
  s->b++; s->bmax = s->b>s->bmax ? s->b : s->bmax;
  *r=0; return r;
}
