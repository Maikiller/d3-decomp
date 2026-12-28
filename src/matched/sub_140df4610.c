extern "C" void sub_140eef1c0(void *);
struct Deleg { void (**vt)(void *, int, int); char ctx[8]; __forceinline ~Deleg() noexcept(false) { void (*f)(void *, int, int) = *vt; f(ctx, 0, 0); } };
struct M { char d[0x48]; __forceinline ~M() noexcept(false) { sub_140eef1c0(this); } };
struct sub_140df4610 { void *head; M m; Deleg d; ~sub_140df4610() noexcept(false); };
sub_140df4610::~sub_140df4610() noexcept(false) {}
