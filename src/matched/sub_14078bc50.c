// sub_14078bc50 - protobuf ByteSize: opcionais por has_bits + repeated message + unknown fields
extern unsigned int sub_140af83c0(unsigned int);   // VarintSize32 fallback
extern int sub_140b01e10(void *);                  // ComputeUnknownFieldsSize
extern void *sub_1401bf7c0(void *, int);           // RepeatedPtrField::Get
extern unsigned int sub_14078bd20(void *);

struct Unk { void *p; void *q; };
struct M {
    void *vt; Unk *unk; unsigned int has_bits[1]; int cached;          // 0x00-0x14
    int rep; int pad1c; int count;                                    // 0x18-0x20
    int pad24[3]; unsigned int a;                                                   // 0x30
    bool has_a() const { bool value = (has_bits[0] & 0x2u) != 0; return value; }
};
inline unsigned int VS(unsigned int v) { if (v < 0x80) return 1; return sub_140af83c0(v); }
inline unsigned int IS(int v) { if (v < 0) return 10; return VS((unsigned int)v); }

int sub_14078bc50(M *m)
{
    int total = 0;
    if (m->has_bits[0] & 0x1feu) {
        if (m->has_a()) {
            total += 1 + VS(m->a);
        }
    }
    total += m->count;
    for (int i = 0; i < m->count; i++) {
        unsigned int n = sub_14078bd20(sub_1401bf7c0(&m->rep, i));
        total += n + VS(n);
    }
    if (m->unk && m->unk->q)
        total += sub_140b01e10(&m->unk);
    m->cached = total;
    return total;
}
