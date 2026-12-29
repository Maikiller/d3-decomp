extern "C" void sub_14016aae0(void *);
struct Obj { virtual void a(); virtual void b(); virtual void c(); };
struct Ref { Obj *p; ~Ref() { if (p) p->c(); } };
struct sub_1401685f0 { void *fields[3]; Ref ref; ~sub_1401685f0(); };
sub_1401685f0::~sub_1401685f0() { sub_14016aae0(this); }
