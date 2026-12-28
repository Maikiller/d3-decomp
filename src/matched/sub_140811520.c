// sub_140811520 - protobuf ByteSize: opcionais por has_bits + repeated message + unknown fields
extern unsigned int sub_140af83c0(unsigned int);   // VarintSize32 fallback
extern int sub_140b01e10(void *);                  // ComputeUnknownFieldsSize
extern void *sub_1401bf7c0(void *, int);           // RepeatedPtrField::Get

struct Unk { void *p; void *q; };
struct S { void *p; unsigned int size; };
struct M {
    void *vt;  // 0x0
    Unk *unk;  // 0x8
    unsigned int has_bits[1];  // 0x10
    int cached;  // 0x14
    int a;  // 0x18
    int b;  // 0x1c
    S *s0;  // 0x20
    S *s1;  // 0x28
    S *s2;  // 0x30
    S *s3;  // 0x38
    S *s4;  // 0x40
    S *s5;  // 0x48
    S *s6;  // 0x50
    int c;  // 0x58
    char pad0[4];
    S *s7;  // 0x60
    S *s8;  // 0x68
    S *s9;  // 0x70
    int rep;  // 0x78
    char pad1[4];
    int count;  // 0x80
    char pad2[12];
    S *q;  // 0x90
    bool has_0() const { bool value = (has_bits[0] & 0x1u) != 0; return value; }
    bool has_1() const { bool value = (has_bits[0] & 0x2u) != 0; return value; }
    bool has_2() const { bool value = (has_bits[0] & 0x4u) != 0; return value; }
    bool has_3() const { bool value = (has_bits[0] & 0x8u) != 0; return value; }
    bool has_4() const { bool value = (has_bits[0] & 0x10u) != 0; return value; }
    bool has_5() const { bool value = (has_bits[0] & 0x20u) != 0; return value; }
    bool has_6() const { bool value = (has_bits[0] & 0x40u) != 0; return value; }
    bool has_7() const { bool value = (has_bits[0] & 0x80u) != 0; return value; }
    bool has_8() const { bool value = (has_bits[0] & 0x100u) != 0; return value; }
    bool has_9() const { bool value = (has_bits[0] & 0x200u) != 0; return value; }
    bool has_10() const { bool value = (has_bits[0] & 0x400u) != 0; return value; }
    bool has_11() const { bool value = (has_bits[0] & 0x800u) != 0; return value; }
    bool has_12() const { bool value = (has_bits[0] & 0x1000u) != 0; return value; }
    bool has_13() const { bool value = (has_bits[0] & 0x2000u) != 0; return value; }
    bool has_15() const { bool value = (has_bits[0] & 0x8000u) != 0; return value; }
    bool has_16() const { bool value = (has_bits[0] & 0x10000u) != 0; return value; }
};
inline unsigned int VS(unsigned int v) { if (v < 0x80) return 1; return sub_140af83c0(v); }
inline unsigned int IS(int v) { if (v < 0) return 10; return VS((unsigned int)v); }
inline unsigned int MS(const S &s) { return VS(s.size) + s.size; }

int sub_140811520(M *m)
{
    int total = 0;
    if (m->has_bits[0] & 0xffu) {
        if (m->has_0()) {
            total += 1 + IS(m->a);
        }
        if (m->has_1()) {
            total += 1 + IS(m->b);
        }
        if (m->has_2()) {
            total += 1 + IS(m->c);
        }
        if (m->has_3()) {
            total += 1 + MS(*m->s0);
        }
        if (m->has_4()) {
            total += 1 + MS(*m->s1);
        }
        if (m->has_5()) {
            total += 1 + MS(*m->s2);
        }
        if (m->has_6()) {
            total += 1 + MS(*m->s3);
        }
        if (m->has_7()) {
            total += 1 + MS(*m->s4);
        }
    }
    if (m->has_bits[0] & 0xff00u) {
        if (m->has_8()) {
            total += 1 + MS(*m->s5);
        }
        if (m->has_9()) {
            total += 1 + MS(*m->s6);
        }
        if (m->has_10()) {
            total += 2;
        }
        if (m->has_11()) {
            total += 1 + MS(*m->s7);
        }
        if (m->has_12()) {
            total += 1 + MS(*m->s8);
        }
        if (m->has_13()) {
            total += 1 + MS(*m->s9);
        }
        if (m->has_15()) {
            total += 3;
        }
    }
    if (m->has_bits[0] & 0xff0000u) {
        if (m->has_16()) {
            total += 2 + MS(*m->q);
        }
    }
    total += m->count;
    for (int i = 0; i < m->count; i++) {
        S *e = (S *)sub_1401bf7c0(&m->rep, i);
        total += MS(*e);
    }
    if (m->unk && m->unk->q)
        total += sub_140b01e10(&m->unk);
    m->cached = total;
    return total;
}
