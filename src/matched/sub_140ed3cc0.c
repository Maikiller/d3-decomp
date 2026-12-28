struct B{virtual void f(int)=0;}; struct D: virtual B{ int x; };
struct S{char p[0x10]; char d[8]; __forceinline D&get(){return *(D*)d;}};
extern "C" void sub_140ed3cc0(S*s){ D&r=s->get(); r.f(0); }
