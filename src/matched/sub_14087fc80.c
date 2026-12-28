// sub_14087fc80 - protobuf ByteSize: opcionais por has_bits + repeated message + unknown fields
extern unsigned int sub_140af83c0(unsigned int);   // VarintSize32 fallback
extern int sub_140b01e10(void *);                  // ComputeUnknownFieldsSize
extern void *sub_1401bf7c0(void *, int);           // RepeatedPtrField::Get
extern unsigned int sub_140748da0(void *);
extern char *g_1417b8f10;
extern int sub_140af8400(unsigned long long);   // VarintSize64 fallback

struct Unk { void *p; void *q; };
struct S { void *p; unsigned int size; };
struct M {
    void *vt;  // 0x0
    Unk *unk;  // 0x8
    unsigned int has_bits[1];  // 0x10
    int cached;  // 0x14
    long long a;  // 0x18
    void *c;  // 0x20
    int b;  // 0x28
    char pad0[4];
    int rep;  // 0x30
    char pad1[4];
    int count;  // 0x38
    char pad2[12];
    long long d;  // 0x48
    bool has_0() const { bool value = (has_bits[0] & 0x1u) != 0; return value; }
    bool has_1() const { bool value = (has_bits[0] & 0x2u) != 0; return value; }
    bool has_2() const { bool value = (has_bits[0] & 0x4u) != 0; return value; }
    bool has_3() const { bool value = (has_bits[0] & 0x8u) != 0; return value; }
    bool has_5() const { bool value = (has_bits[0] & 0x20u) != 0; return value; }
    bool has_6() const { bool value = (has_bits[0] & 0x40u) != 0; return value; }
};
inline unsigned int VS(unsigned int v) { if (v < 0x80) return 1; return sub_140af83c0(v); }
inline unsigned int IS(int v) { if (v < 0) return 10; return VS((unsigned int)v); }
inline unsigned int MS(const S &s) { return VS(s.size) + s.size; }

int sub_14087fc80(M *m)
{
    int total = 0;
    if (m->has_bits[0] & 0xffu) {
        if (m->has_0()) {
            total += 1 + sub_140af8400(m->a);
        }
        if (m->has_1()) {
            total += 1 + IS(m->b);
        }
        if (m->has_2()) {
            void *p = m->c;
            if (!p) p = *(void **)(g_1417b8f10 + 0x20);
            unsigned int n = sub_140748da0(p);
            total += 1 + VS(n) + n;
        }
        if (m->has_3()) {
            total += 1 + 4;
        }
        if (m->has_5()) {
            total += 1 + sub_140af8400(m->d);
        }
        if (m->has_6()) {
            total += 1 + 4;
        }
    }
    total += m->count;
    for (int i = 0; i < m->count; i++) {
        unsigned int n = sub_140748da0(sub_1401bf7c0(&m->rep, i));
        total += n + VS(n);
    }
    if (m->unk && m->unk->q)
        total += sub_140b01e10(&m->unk);
    m->cached = total;
    return total;
}
