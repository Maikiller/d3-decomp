struct Dev { virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();
virtual void a0();virtual void a1();virtual void a2();virtual void a3();virtual void a4();virtual void a5();virtual void a6();virtual void a7();virtual void a8();virtual void a9();
virtual void b0();virtual void b1();virtual void b2();virtual void b3();virtual void b4();virtual void b5();virtual void b6();virtual void b7();virtual void b8();virtual void b9();
virtual void c0();virtual void c1();virtual void c2();virtual void c3();virtual void c4();virtual void c5();virtual void c6();virtual void c7();virtual void c8();virtual void c9();
virtual void d0();virtual void d1();virtual void d2();virtual void d3();virtual void d4();virtual void d5();virtual void d6();virtual void d7();virtual void d8();virtual void d9();
virtual void e0();virtual void e1();virtual void e2();virtual void e3();virtual void e4();virtual void e5();virtual void e6();
virtual void Set(int,int); };
static int G(int x);
struct S { char pad[0x4c8]; Dev* d; void f(int m); };
void S::f(int m){
  d->Set(0x17, G(m));
  d->Set(7, m!=8);
}
#pragma code_seg(".text$y")
__declspec(noinline) static int G(int x){
  int r=1;
  switch(x){
  case 0: r=1; break;
  case 1: r=2; break;
  case 2: r=3; break;
  case 3: r=4; break;
  case 4: r=5; break;
  case 5: r=6; break;
  case 6: r=7; break;
  case 7: r=8; break;
  case 8: r=1; break;
  }
  return r;
}
