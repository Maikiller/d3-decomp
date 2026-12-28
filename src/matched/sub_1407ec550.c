extern "C" { extern char g_1410bb4a8; void sub_1407ec4d0(void *); void sub_1407ec2a0(void *); void sub_14068a360(void *); }
struct Base { void *table; void *field; __forceinline ~Base() noexcept(false) { sub_1407ec4d0(this); } };
struct First { char data[0x30]; __forceinline ~First() noexcept(false) { sub_1407ec2a0(this); } };
struct Second { char d; __forceinline ~Second() noexcept(false) { sub_14068a360(this); } };
struct FirstMember : First { __forceinline ~FirstMember() noexcept(false) {} };
struct SecondMember : Second { __forceinline ~SecondMember() noexcept(false) {} };
struct sub_1407ec550 : Base { FirstMember first; SecondMember second; ~sub_1407ec550() noexcept(false); };
sub_1407ec550::~sub_1407ec550() noexcept(false) { table = &g_1410bb4a8; }
