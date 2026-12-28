extern "C" { extern char g_1410ddb58; void sub_1408b7f30(void *); void sub_14056ae80(void *); void sub_140af6cf0(void *); void sub_140af5fe0(void *); }
struct Base { void *vt; __forceinline ~Base() noexcept(false) { sub_140af5fe0(this); } };
struct U { char d[0x10]; __forceinline ~U() noexcept(false) { sub_140af6cf0(this); } };
struct R { char d[0x18]; __forceinline ~R() noexcept(false) { sub_14056ae80(this); } };
struct sub_1408b4e00 : Base { U u; R a, b; ~sub_1408b4e00() noexcept(false); };
sub_1408b4e00::~sub_1408b4e00() noexcept(false) { vt = &g_1410ddb58; sub_1408b7f30(this); }
