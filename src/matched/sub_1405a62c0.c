struct E { char p[0x8]; ~E(); };
struct A { char pad[0x8]; E arr[0x4]; ~A(); };
A::~A() {}
