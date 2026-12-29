typedef unsigned __int64 u64;
extern "C" void sub_140a589a0(void *), sub_140a53ad0(void *, void *);
extern "C" char g_1410892b0[], g_141158b68[];
struct B0 { void *vt; B0() { *(void *volatile *)&vt = g_1410892b0; } };
struct B1 : B0 { B1() { *(void *volatile *)&vt = g_141158b68; } };
struct Str { char *p; u64 n; u64 cap; char buf[16]; Str() : n(0) { p = buf; cap = 0x800000000000000fULL; buf[0] = 0; } ~Str(); };
struct sub_140a51480 : B1 { Str s; sub_140a51480(void *from); };
sub_140a51480::sub_140a51480(void *from) {
    sub_140a589a0(this);
    sub_140a53ad0(this, from);
}
