extern "C" { extern char g_1411680f0; void sub_140b176c0(void *); void sub_14071ec60(void *); void sub_140af6cf0(void *); void sub_140af5fe0(void *); }
struct Base { void *vt; __forceinline ~Base() noexcept(false) { sub_140af5fe0(this); } };
struct U { char d[0x10]; __forceinline ~U() noexcept(false) { sub_140af6cf0(this); } };
struct R { char d[0x18]; __forceinline ~R() noexcept(false) { sub_14071ec60(this); } };
struct sub_140b08970 : Base { U u; R a, b; ~sub_140b08970() noexcept(false); };
sub_140b08970::~sub_140b08970() noexcept(false) { vt = &g_1411680f0; sub_140b176c0(this); }
