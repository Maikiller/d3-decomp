void sub_140af93d0(int, __int64, void *);
void sub_140af9260(int, int, void *);
void sub_140af92b0(int, unsigned, void *);
void sub_140b04570(void *, void *);
struct U { void *p; __int64 n; };
struct M {
    void *vt; U *meta; unsigned has[1]; int pad; __int64 a; int b; unsigned c;
    bool ha() const { return (has[0] & 1u) != 0; }
    bool hb() const { return (has[0] & 2u) != 0; }
    bool hc() const { return (has[0] & 4u) != 0; }
    void sub_1407bb0c0(void *out) const noexcept;
};
void M::sub_1407bb0c0(void *out) const noexcept
{
    if (ha()) sub_140af93d0(1, a, out);
    if (hb()) sub_140af9260(2, b, out);
    if (hc()) sub_140af92b0(3, c, out);
    if (meta && meta->n)
        sub_140b04570((void *)&meta, out);
}
