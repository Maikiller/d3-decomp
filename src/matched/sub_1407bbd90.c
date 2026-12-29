struct Unk { void *a; unsigned __int64 n; };
struct Meta { Unk *p; bool have() const { return p && p->n; } };
extern "C" void sub_140af93d0(int, void *, void *), sub_140af9030(int, bool, void *), sub_140b04570(Meta *, void *);
struct M {
    void *vt; Meta meta; unsigned has; bool has1() const { return (has & 1) != 0; } bool has2() const { return (has & 2) != 0; } bool has4() const { return (has & 4) != 0; } void *f18; bool f20;
};
extern "C" void sub_1407bbd90(M *m, void *out) {
    if (m->has1()) sub_140af93d0(1, m->f18, out);
    if (m->has2()) sub_140af9030(2, m->f20, out);
    if (m->meta.have()) sub_140b04570(&m->meta, out);
}
