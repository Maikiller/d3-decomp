__declspec(dllimport) void F(int,int);
struct K{int a,b;}; struct S{char p[0x1c]; int x; char q[0x228]; K k;};
void f(S*s,K*k){if(!s->x && (k->a!=s->k.a || k->b!=s->k.b)){F(k->a,k->b); s->k=*k;}}
