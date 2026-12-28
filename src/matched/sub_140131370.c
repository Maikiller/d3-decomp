typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
struct S { u8 pad[0x10]; i64 lim; int sz; };
struct R { i64 off, len; int cnt; };
__forceinline i64 adown(i64 v, int a) { return v - v % a; }
__forceinline i64 aup(i64 v, int a) { return adown(v + (a - 1), a); }
__forceinline const i64 &mn(const i64 &a, const i64 &b) { return b < a ? b : a; }
void sub_140131370(S *s, R *r) {
    if (!r->len) { r->cnt = 0; return; }
    int a = s->sz;
    i64 end = mn(aup(r->off + r->len, a), s->lim);
    r->off = adown(r->off, a);
    r->len = end - r->off;
    r->cnt = (int)((r->len + s->sz - 1) / s->sz); }
