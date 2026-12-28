struct R { int a,b,c; bool v; };
struct O { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual R get(int); };
struct X { int a,b,c; char p[0x2b8]; int k; int f; };
void sub_1406be280(X*, X*);
void sub_1406bb680(O* o, int id, X* x){ x->k=id; x->f=1; R r=o->get(id); if(r.v){ x->a=r.a; x->b=r.b; x->c=r.c; } sub_1406be280(x,x); }
