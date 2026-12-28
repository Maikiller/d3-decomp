extern "C" void sub_140f17e20(void*);
struct Ops{ void (*f)(void*,void*,int); };
struct Fn{ Ops *ops; char buf[0x10]; ~Fn(){ ops->f(buf,0,0); } };
struct B{ char p[0x28]; ~B(){ sub_140f17e20(this); } };
struct RC{ virtual void del(int); int ref; };
struct P{ RC *p; ~P(){ RC *r=p; if(r){ if(--r->ref==0) r->del(1); } } };
struct S{ char p[8]; Fn fn; B b; P r; ~S(); };
S::~S(){}
