typedef unsigned char u8;
typedef unsigned int u32;
struct Msg;
struct Vec { void *a; void *end; };
struct Unk { Vec *v; bool empty() const { return !v || !v->end; } };
extern "C" u8 *sub_140b046f0(const Unk *, u8 *);
extern "C" u8 *sub_140747de0(int, const Msg &, u8 *);
extern "C" char *g_14178f660;
struct Self {
    void *vt; Unk uf; u32 has_bits[1]; int size; Msg *x_;
    bool has_x() const { return (has_bits[0] & 0x1u) != 0; }
    const Msg &x() const { return x_ != 0 ? *x_ : *((Self *)g_14178f660)->x_; }
    const Unk &unknown_fields() const { return uf; }
    Unk *mutable_uf() { return &uf; }
    u8 *sub_1407c1a50(u8 *target) const;
};
u8 *Self::sub_1407c1a50(u8 *target) const {
    if (has_x()) { target = sub_140747de0(1, this->x(), target); }
    if (!unknown_fields().empty()) { target = sub_140b046f0(&uf, target); }
    return target;
}
