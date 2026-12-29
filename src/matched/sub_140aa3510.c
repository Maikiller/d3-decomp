typedef unsigned __int64 u64;
extern "C" void sub_140aa47a0(void *), sub_140aa3e50(void *, void *);
extern "C" char g_1410892b0[], g_14115eab0[];
struct B0 { void *vt; B0() { *(void *volatile *)&vt = g_1410892b0; } };
struct B1 : B0 { B1() { *(void *volatile *)&vt = g_14115eab0; } };
struct Str { char *p; u64 n; u64 cap; char buf[16]; Str() : n(0) { p = buf; cap = 0x800000000000000fULL; buf[0] = 0; } ~Str(); };
struct sub_140aa3510 : B1 { Str s; sub_140aa3510(void *from); };
sub_140aa3510::sub_140aa3510(void *from) {
    sub_140aa47a0(this);
    sub_140aa3e50(this, from);
}
