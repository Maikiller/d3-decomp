struct A { virtual void a(); }; struct B { virtual void b(); };
#pragma code_seg(".text$zz")
struct C : A, B { C(){} virtual void b(); };
C* mk(){ return new C; }
