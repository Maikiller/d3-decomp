struct E { char p[0x28]; ~E(); };
struct A { char pad[0x20]; E arr[0x21]; ~A(); };
A::~A() {}
