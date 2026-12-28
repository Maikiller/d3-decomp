// flags: /O2 /GS- /TP
struct T{ virtual void f0();virtual void f1();virtual void f2();virtual void f3();virtual void f4();virtual void f5();virtual void f6();virtual void f7();virtual void f8();virtual void f9();virtual void f10();virtual void f11();virtual int f12(void*); };
struct S{ char p[0x20]; T* t; }; S* c1(); void c2(int);
extern "C" void sub_140522070(void* a){ c2(c1()->t->f12(a)); }
