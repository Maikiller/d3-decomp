void sub_1408615d0(void *);
void sub_140851c90(void *);
struct B { char d[0x30]; ~B(); };
struct C { char d[8]; __forceinline ~C() { sub_1408615d0(this); } };
struct I : B { C c; };
struct sub_1404f1280 { char p[0x10]; I i; ~sub_1404f1280(); };
sub_1404f1280::~sub_1404f1280() {}
