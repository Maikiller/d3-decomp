// sub_140ab0c20
struct I{virtual void a();virtual void b();virtual void c();virtual void d();};
struct G{I*p;bool f;};
extern "C" void sub_140ab0c20(G*g) noexcept { if(g->f) g->p->d(); }
