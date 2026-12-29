struct VT { void (*fn)(void *, void *, int); };
extern "C" void sub_140f251c0(void *);
struct A { VT *mgr; char s[0x10]; ~A() { void (*f)(void *, void *, int) = mgr->fn; f((char *)this + 0x8, 0, 0); } };
struct M { char d[0x50]; ~M() noexcept; };
struct sub_140e236f0 { char pad[0x8]; M m; A a; ~sub_140e236f0(); };
sub_140e236f0::~sub_140e236f0() {}
