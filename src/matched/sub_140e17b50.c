extern "C" void sub_14097d070(void*);
struct Ops{ void (*f)(void*,void*,int); };
struct Fn{ Ops *ops; char buf[0x10]; ~Fn(){ ops->f(buf,0,0); } };
struct B{ char p[8]; ~B(){ sub_14097d070(this); } };
struct M{ char q[8]; Fn fn; B b; };
struct S{ char p[8]; M m; ~S(); };
S::~S(){}
