typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned char u8;
typedef struct V V; struct V{ void (**vt)(V*,int); }; extern V*g; extern V d;
void f(V*n){ if(g!=&d && g) g->vt[0](g,1); g=n; }
