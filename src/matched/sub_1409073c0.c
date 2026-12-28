struct Ops{void(*d)(void*,void*,void*);}; struct S{char p[0x18]; Ops*o; char data[8];};
extern "C" void sub_1409073c0(S*s) noexcept { s->o->d(s->data,0,0); }
