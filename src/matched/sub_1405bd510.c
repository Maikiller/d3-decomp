// flags: /O2 /TP /GS-
struct V{ float a,b,c,d; }; struct S{ void* p; V v; }; extern "C" void g(void*,V,int,void*);
extern "C" void sub_1405bd510(S* s,int n,void* z){ g(s->p,s->v,n,z); }
