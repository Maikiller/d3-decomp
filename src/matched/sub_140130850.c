extern "C" void sub_140175470(void *, unsigned __int64);
extern "C" char g_140fc9e58[];
struct Obj { virtual ~Obj(); };
struct H { Obj *p; void *x; ~H() { if (p) delete p; x = 0; } };
struct S { void *vt; H h; ~S() { vt = g_140fc9e58; } };
extern "C" S *sub_140130850(S *s, unsigned int flags) {
    s->~S();
    if (flags & 1) sub_140175470(s, 0x48);
    return s;
}
