struct E { char p[0x18]; ~E(); };
struct A { char pad[0x8]; E arr[0x80]; ~A(); };
A::~A() {}
