// sub_140861cb0 - protobuf ByteSize: opcionais por has_bits + repeated message + unknown fields
extern unsigned int sub_140af83c0(unsigned int);   // VarintSize32 fallback
extern int sub_140b01e10(void *);                  // ComputeUnknownFieldsSize
extern void *sub_1401bf7c0(void *, int);           // RepeatedPtrField::Get
extern unsigned int sub_14078ce30(void *);
extern unsigned int sub_14086d580(void *);
extern unsigned int sub_14086cdb0(void *);
extern char *g_1417a8c98;

struct Unk { void *p; void *q; };
struct S { void *p; unsigned int size; };
struct M {
    void *vt;  // 0x0
    Unk *unk;  // 0x8
    unsigned int has_bits[1];  // 0x10
    int cached;  // 0x14
    void *m1;  // 0x18
    unsigned int a;  // 0x20
    char pad0[4];
    S *s;  // 0x28
    int z30;  // 0x30
    unsigned int e;  // 0x34
    void *m2;  // 0x38
    int rep;  // 0x40
    char pad1[4];
    int count;  // 0x48
    char pad2[12];
    int z58;  // 0x58
    int z5c;  // 0x5c
    int z60;  // 0x60
    int z64;  // 0x64
    char pad3[4];
    int z6c;  // 0x6c
    unsigned int u14;  // 0x70
    int z74;  // 0x74
    unsigned int u78;  // 0x78
    unsigned int u7c;  // 0x7c
    unsigned int u80;  // 0x80
    unsigned int u84;  // 0x84
    int z88;  // 0x88
    int z8c;  // 0x8c
    unsigned int u90;  // 0x90
    unsigned int u94;  // 0x94
    void *m3;  // 0x98
    unsigned int u25;  // 0xa0
    bool has_0() const { bool value = (has_bits[0] & 0x1u) != 0; return value; }
    bool has_1() const { bool value = (has_bits[0] & 0x2u) != 0; return value; }
    bool has_2() const { bool value = (has_bits[0] & 0x4u) != 0; return value; }
    bool has_3() const { bool value = (has_bits[0] & 0x8u) != 0; return value; }
    bool has_4() const { bool value = (has_bits[0] & 0x10u) != 0; return value; }
    bool has_5() const { bool value = (has_bits[0] & 0x20u) != 0; return value; }
    bool has_6() const { bool value = (has_bits[0] & 0x40u) != 0; return value; }
    bool has_8() const { bool value = (has_bits[0] & 0x100u) != 0; return value; }
    bool has_9() const { bool value = (has_bits[0] & 0x200u) != 0; return value; }
    bool has_10() const { bool value = (has_bits[0] & 0x400u) != 0; return value; }
    bool has_11() const { bool value = (has_bits[0] & 0x800u) != 0; return value; }
    bool has_12() const { bool value = (has_bits[0] & 0x1000u) != 0; return value; }
    bool has_13() const { bool value = (has_bits[0] & 0x2000u) != 0; return value; }
    bool has_14() const { bool value = (has_bits[0] & 0x4000u) != 0; return value; }
    bool has_15() const { bool value = (has_bits[0] & 0x8000u) != 0; return value; }
    bool has_16() const { bool value = (has_bits[0] & 0x10000u) != 0; return value; }
    bool has_17() const { bool value = (has_bits[0] & 0x20000u) != 0; return value; }
    bool has_18() const { bool value = (has_bits[0] & 0x40000u) != 0; return value; }
    bool has_19() const { bool value = (has_bits[0] & 0x80000u) != 0; return value; }
    bool has_20() const { bool value = (has_bits[0] & 0x100000u) != 0; return value; }
    bool has_21() const { bool value = (has_bits[0] & 0x200000u) != 0; return value; }
    bool has_22() const { bool value = (has_bits[0] & 0x400000u) != 0; return value; }
    bool has_23() const { bool value = (has_bits[0] & 0x800000u) != 0; return value; }
    bool has_24() const { bool value = (has_bits[0] & 0x1000000u) != 0; return value; }
    bool has_25() const { bool value = (has_bits[0] & 0x2000000u) != 0; return value; }
};
inline unsigned int VS(unsigned int v) { if (v < 0x80) return 1; return sub_140af83c0(v); }
inline unsigned int IS(int v) { if (v < 0) return 10; return VS((unsigned int)v); }
inline unsigned int MS(const S &s) { return VS(s.size) + s.size; }

int sub_140861cb0(M *m)
{
    int total = 0;
    if (m->has_bits[0] & 0xffu) {
        if (m->has_0()) {
            total += 1 + VS(m->a);
        }
        if (m->has_1()) {
            void *p = m->m1;
            if (!p) p = *(void **)(g_1417a8c98 + 0x18);
            unsigned int n = sub_14078ce30(p);
            total += 1 + VS(n) + n;
        }
        if (m->has_2()) {
            total += 1 + MS(*m->s);
        }
        if (m->has_3()) {
            total += 5;
        }
        if (m->has_4()) {
            total += 1 + VS((unsigned int)((m->z30 << 1) ^ (m->z30 >> 31)));
        }
        if (m->has_5()) {
            total += 1 + VS(m->e);
        }
        if (m->has_6()) {
            void *p = m->m2;
            if (!p) p = *(void **)(g_1417a8c98 + 0x38);
            unsigned int n = sub_14086d580(p);
            total += 1 + VS(n) + n;
        }
    }
    if (m->has_bits[0] & 0xff00u) {
        if (m->has_8()) {
            total += 1 + VS((unsigned int)((m->z58 << 1) ^ (m->z58 >> 31)));
        }
        if (m->has_9()) {
            total += 1 + VS((unsigned int)((m->z5c << 1) ^ (m->z5c >> 31)));
        }
        if (m->has_10()) {
            total += 1 + VS((unsigned int)((m->z60 << 1) ^ (m->z60 >> 31)));
        }
        if (m->has_11()) {
            total += 1 + VS((unsigned int)((m->z64 << 1) ^ (m->z64 >> 31)));
        }
        if (m->has_12()) {
            total += 5;
        }
        if (m->has_13()) {
            total += 1 + VS((unsigned int)((m->z6c << 1) ^ (m->z6c >> 31)));
        }
        if (m->has_14()) {
            total += 1 + VS(m->u14);
        }
        if (m->has_15()) {
            total += 2 + VS((unsigned int)((m->z74 << 1) ^ (m->z74 >> 31)));
        }
    }
    if (m->has_bits[0] & 0xff0000u) {
        if (m->has_16()) {
            total += 2 + VS(m->u78);
        }
        if (m->has_17()) {
            total += 2 + VS(m->u7c);
        }
        if (m->has_18()) {
            total += 2 + VS(m->u80);
        }
        if (m->has_19()) {
            total += 2 + VS(m->u84);
        }
        if (m->has_20()) {
            total += 2 + VS((unsigned int)((m->z88 << 1) ^ (m->z88 >> 31)));
        }
        if (m->has_21()) {
            total += 2 + VS((unsigned int)((m->z8c << 1) ^ (m->z8c >> 31)));
        }
        if (m->has_22()) {
            total += 2 + VS(m->u90);
        }
        if (m->has_23()) {
            total += 2 + VS(m->u94);
        }
    }
    if (m->has_bits[0] & 0xff000000u) {
        if (m->has_24()) {
            void *p = m->m3;
            if (!p) p = *(void **)(g_1417a8c98 + 0x98);
            unsigned int n = sub_14078ce30(p);
            total += 2 + VS(n) + n;
        }
        if (m->has_25()) {
            total += 2 + VS(m->u25);
        }
    }
    total += m->count;
    for (int i = 0; i < m->count; i++) {
        unsigned int n = sub_14086cdb0(sub_1401bf7c0(&m->rep, i));
        total += n + VS(n);
    }
    if (m->unk && m->unk->q)
        total += sub_140b01e10(&m->unk);
    m->cached = total;
    return total;
}
