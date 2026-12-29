struct Unk { void *a; unsigned __int64 n; };
struct Meta { Unk *p; bool have() const { return p && p->n; } };
extern "C" void sub_140af9630(int, void *, void *), sub_140af9710(int, int, void *), sub_140af9630(int, void *, void *), sub_140b04570(Meta *, void *);
struct M { void *vt; Meta meta; unsigned has; bool has1() const { return (has & 1) != 0; } bool has2() const { return (has & 2) != 0; } bool has4() const { return (has & 4) != 0; } void *f18; void *f20; int f28; };
extern "C" void sub_140949830(M *m, void *out) {
    if (m->has1()) sub_140af9630(1, m->f18, out);
    if (m->has2()) sub_140af9710(2, m->f28, out);
    if (m->has4()) sub_140af9630(3, m->f20, out);
    if (m->meta.have()) sub_140b04570(&m->meta, out);
}
