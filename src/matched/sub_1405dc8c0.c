extern "C" { extern char g_14106e4e0; void sub_140a43210(void *); }
struct M { char d[0x20]; __forceinline ~M() noexcept(false) { sub_140a43210(this); } };
struct sub_1405dc8c0 { void *vt; void *f8; M a, b; ~sub_1405dc8c0() noexcept(false); };
sub_1405dc8c0::~sub_1405dc8c0() noexcept(false) { vt = &g_14106e4e0; }
