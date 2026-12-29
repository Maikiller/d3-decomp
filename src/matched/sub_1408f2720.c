void sub_140af9710(int, int, void *);
void sub_140af93d0(int, __int64, void *);
void sub_140af93d0(int, __int64, void *);
void sub_140b04570(void *, void *);
struct U { void *p; __int64 n; };
struct M {
    void *vt; U *meta; unsigned has[1]; int pad; __int64 b; __int64 c; int a;
    bool ha() const { return (has[0] & 1u) != 0; }
    bool hb() const { return (has[0] & 2u) != 0; }
    bool hc() const { return (has[0] & 4u) != 0; }
    void sub_1408f2720(void *out) const noexcept;
};
void M::sub_1408f2720(void *out) const noexcept
{
    if (ha()) sub_140af9710(1, a, out);
    if (hb()) sub_140af93d0(2, b, out);
    if (hc()) sub_140af93d0(3, c, out);
    if (meta && meta->n)
        sub_140b04570((void *)&meta, out);
}
