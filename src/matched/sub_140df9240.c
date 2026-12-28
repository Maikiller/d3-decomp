extern "C" { void sub_1409353b0(void*); void sub_140efe770(void*); }
struct Ops{ void (*f)(void*,void*,int); };
struct Fn{ Ops *ops; char buf[0x10]; ~Fn(){ ops->f(buf,0,0); } };
struct B{ char p[0x38]; ~B(){ sub_140efe770(this); } };
struct C{ char p[8]; ~C(){ sub_1409353b0(this); } };
struct S{ char p[8]; Fn fn; B b; C c; ~S(); };
S::~S(){}
