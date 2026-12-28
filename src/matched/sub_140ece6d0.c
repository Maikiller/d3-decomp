void sub_1409356b0(void *);
void sub_1409353b0(void *);
struct B { char d[0x20]; ~B(); };
struct C { char d[8]; __forceinline ~C() { sub_1409356b0(this); } };
struct I : B { C c; };
struct sub_140ece6d0 { char p[0x8]; I i; ~sub_140ece6d0(); };
sub_140ece6d0::~sub_140ece6d0() {}
