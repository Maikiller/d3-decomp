extern "C" void sub_140175be0(void *);
struct M0 { ~M0(); char p[0xa8]; };
struct Arr { void *p; long long n; long long cap; ~Arr() { if (cap >= 0) sub_140175be0(p); } };
struct Mx { ~Mx(); char c; };
struct G { M0 a; Arr arr; char pad[0x10]; Mx x; };
G g_1416f31f0;
