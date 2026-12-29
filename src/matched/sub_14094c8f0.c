typedef __int64 i64;
extern "C" void sub_140175be0(void *), sub_140175470(void *, unsigned __int64);
struct Str { void *p; i64 n; i64 cap; i64 x; ~Str() { if (cap >= 0) sub_140175be0(p); } };
inline void operator delete(void *p, unsigned __int64 n) { sub_140175470(p, n); }
extern "C" Str *g_14180aec8;
struct Msg { virtual void *del(int); };
struct M { char pad[0x18]; Str *a; Msg *msg; char pad2[8]; Str *b; Str *c; };
extern "C" M *g_1418082c0;
static __forceinline void drop(Str *s) {
    if (s != g_14180aec8 && s) { s->~Str(); sub_140175470(s, 0x28); }
}
extern "C" void sub_14094c8f0(M *m) {
    drop(m->a);
    drop(m->b);
    drop(m->c);
    if (m != g_1418082c0 && m->msg) m->msg->del(1);
}
