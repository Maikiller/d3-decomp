typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned char u8;
typedef struct N N; struct N{N*l; N*p; N*r; u8 c; u8 nil; int key;};
typedef struct{ char pad[0x20]; int key; char pad2[0xd4]; u64 val; }V;
u64 f(char*t,int*k){ N*w=*(N**)(t+0x58); N*head=w; N*n=w->p;
 while(!n->nil){ if(((V*)n)->key<*k) n=n->r; else { w=n; n=n->l; } }
 if(!w->nil && !(*k<((V*)w)->key) && w!=head) return ((V*)w)->val; return 0; }
