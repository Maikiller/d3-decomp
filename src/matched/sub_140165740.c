typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define I(p,o) (*(int*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
typedef struct N{struct N*l,*p,*r;char c,nil;}N;
N** sub_140165740(N**it){N*n=*it; if(n->r->nil){N*m; for(m=n->p;!m->nil;m=m->p){ if(n!=m->r) break; *it=m; n=m;} *it=m;} else {N*m=n->r; while(!m->l->nil) m=m->l; *it=m;} return it;}
