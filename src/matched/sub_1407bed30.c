struct Unk { void *a; unsigned __int64 n; };
struct Meta { Unk *p; bool have() const { return p && p->n; } };
struct Def { char pad[0x18]; void *sub; };
extern "C" void *sub_1407839c0(int, const void *, void *), *sub_14072d3e0(int, int, void *), *sub_140b046f0(Meta *, void *);
extern "C" Def *g_14178f740;
struct M { void *vt; Meta meta; unsigned has; bool has1() const { return (has & 1) != 0; } bool has2() const { return (has & 2) != 0; } bool has4() const { return (has & 4) != 0; } void *f18; int f20; };
extern "C" void *sub_1407bed30(M *m, void *t) {
    if (m->has1()) t = sub_1407839c0(1, m->f18 ? m->f18 : g_14178f740->sub, t);
    if (m->has2()) t = sub_14072d3e0(2, m->f20, t);
    if (m->meta.have()) return sub_140b046f0(&m->meta, t);
    return t;
}
