extern "C" void sub_14072e9a0(void*);
struct In{ void *p; int n; ~In(){ p=0; } };
struct Mid{ In i; ~Mid(){ i.n=0; i.p=(char*)this+0xc; } };
struct Out{ Mid m; };
struct S{ char x[0x10]; Out o; ~S(){ sub_14072e9a0(this); } }; struct U{ S s; ~U(); }; U::~U(){}
