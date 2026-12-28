// sub_140b78120
struct I{virtual void a();virtual void b();virtual void c();virtual void d();virtual void e();virtual void f();virtual void g();virtual void h(void*);};
struct G{I*p;void*q;};
extern "C" void sub_140b78120(G*g) noexcept { if(g->q) g->p->h(g->q); }
