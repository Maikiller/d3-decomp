struct M { ~M(); };
struct S { virtual void v(); char pad[0x208]; M m; ~S(); };
S::~S() {}
