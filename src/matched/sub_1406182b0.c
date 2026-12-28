extern "C" { void sub_14095a280(void*); void sub_1406e85b0(void*,void*); }
struct R{ char b[0x40]; R(){ sub_14095a280(this); } ~R(); };
struct S{ R f(); };
R S::f(){ R r; sub_1406e85b0((char*)this+0x7dc,&r); return r; }
