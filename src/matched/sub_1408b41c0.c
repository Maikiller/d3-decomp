typedef unsigned __int64 u64; typedef unsigned int u32; typedef unsigned char u8;
typedef struct { u64 x,y,z; } V; typedef struct { int a,b,c,d; void*p; V v; } E; typedef struct { char p[0x30]; int n; int q; E e[1]; } S;
void sub_1408b41c0(S*s,void*p,int k,V*v){ if(p){ E*e=&s->e[s->n]; e->p=p; e->a=0; e->b=k; e->c=0; e->v=*v; s->n++; } }
