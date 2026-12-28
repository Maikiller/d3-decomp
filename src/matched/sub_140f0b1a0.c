typedef unsigned char u8;
typedef unsigned int u32;
struct Msg;
struct Vec { void *a; void *end; };
struct Unk { Vec *v; bool empty() const { return !v || !v->end; } };
extern "C" u8 *sub_140b046f0(const Unk *, u8 *);
extern "C" u8 *sub_140ee4220(int, const Msg &, u8 *);
extern "C" char *g_1418721a8;
struct Self {
    void *vt; Unk uf; u32 has_bits[1]; int size; Msg *x_;
    bool has_x() const { return (has_bits[0] & 0x1u) != 0; }
    const Msg &x() const { return x_ != 0 ? *x_ : *((Self *)g_1418721a8)->x_; }
    const Unk &unknown_fields() const { return uf; }
    Unk *mutable_uf() { return &uf; }
    u8 *sub_140f0b1a0(u8 *target) const;
};
u8 *Self::sub_140f0b1a0(u8 *target) const {
    if (has_x()) { target = sub_140ee4220(12, this->x(), target); }
    if (!unknown_fields().empty()) { target = sub_140b046f0(&uf, target); }
    return target;
}
