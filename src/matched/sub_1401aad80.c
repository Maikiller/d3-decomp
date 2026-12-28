struct VP { int x,y,w,h; float zn,zf; };
struct R { int l,t,r,b; };
struct Dev { virtual void s0();virtual void s1();virtual void s2();virtual void s3();virtual void s4();virtual void s5();virtual void s6();virtual void s7();virtual void s8();virtual void s9();
virtual void a0();virtual void a1();virtual void a2();virtual void a3();virtual void a4();virtual void a5();virtual void a6();virtual void a7();virtual void a8();virtual void a9();
virtual void b0();virtual void b1();virtual void b2();virtual void b3();virtual void b4();virtual void b5();virtual void b6();virtual void b7();virtual void b8();virtual void b9();
virtual void c0();virtual void c1();virtual void c2();virtual void c3();virtual void c4();virtual void c5();virtual void c6();virtual void c7();virtual void c8();virtual void c9();
virtual void d0();virtual void d1();virtual void d2();virtual void d3();virtual void d4();virtual void d5();virtual void d6();
virtual void SetViewport(VP*); };
struct S { char pad[0x4c8]; Dev* d; void f(R* r); };
void S::f(R* r){
  VP v;
  v.x=r->l; v.y=r->t; v.w=r->r-r->l; v.h=r->b-r->t; v.zn=0.0f; v.zf=1.0f;
  d->SetViewport(&v);
}
