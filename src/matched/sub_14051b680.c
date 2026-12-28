extern char g1;
struct B { const void* vt; char pad[0x18]; ~B() noexcept(false); };
struct E { ~E() noexcept(false); char pad[0x230]; };
struct S : B { E* arr; ~S() noexcept(false); };
S::~S() noexcept(false) { vt=&g1; delete[] arr; arr=0; }
