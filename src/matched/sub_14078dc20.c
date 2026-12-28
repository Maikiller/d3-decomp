// sub_14078dc20 - protobuf ByteSize: opcionais por has_bits + repeated message + unknown fields
extern unsigned int sub_140af83c0(unsigned int);   // VarintSize32 fallback
extern int sub_140b01e10(void *);                  // ComputeUnknownFieldsSize
extern void *sub_1401bf7c0(void *, int);           // RepeatedPtrField::Get
extern unsigned int sub_140861cb0(void *);
extern unsigned int sub_1408ab750(void *);
extern char *g_14178f458;
struct Unk { void *p; void *q; };
struct M {
    void *vt; Unk *unk; unsigned int has_bits[1]; int cached;          // 0x00-0x14
    void *a; int rep; int pad24; int count;                          // 0x18-0x28
    bool has_a() const { bool value = (has_bits[0] & 0x1u) != 0; return value; }
};
inline unsigned int VS(unsigned int v) { if (v < 0x80) return 1; return sub_140af83c0(v); }
inline unsigned int IS(int v) { if (v < 0) return 10; return VS((unsigned int)v); }

int sub_14078dc20(M *m)
{
    int total = 0;
    if (m->has_bits[0] & 0xffu) {
        if (m->has_a()) {
            void *p = m->a;
            if (!p) p = *(void **)(g_14178f458 + 0x18);
            unsigned int n = sub_1408ab750(p);
            total += 1 + VS(n) + n;
        }
    }
    total += m->count;
    for (int i = 0; i < m->count; i++) {
        unsigned int n = sub_140861cb0(sub_1401bf7c0(&m->rep, i));
        total += n + VS(n);
    }
    if (m->unk && m->unk->q)
        total += sub_140b01e10(&m->unk);
    m->cached = total;
    return total;
}
