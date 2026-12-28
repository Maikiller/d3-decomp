// sub_140af7610
struct I{virtual void a();virtual void b();virtual void c(int);};
struct G{I*p;void*q;int n;};
extern "C" void sub_140af7610(G*g) noexcept { int n=g->n; if(n>0) g->p->c(n); }
