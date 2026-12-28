typedef unsigned __int64 u64;
typedef struct { char pad[0xc]; int h; u64 b; u64 a; } S;
int g(void*,int,int);
bool f(S *s, u64 a, u64 b, void *c){ bool r=false; if(a>=s->a && s->b==b){ if(s->h==g(c,(int)b,0)) r=true; } return r; }
