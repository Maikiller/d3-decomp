// sub_1408be0d0 - protobuf ByteSize: opcionais por has_bits + repeated message + unknown fields
extern unsigned int sub_140af83c0(unsigned int);   // VarintSize32 fallback
extern int sub_140b01e10(void *);                  // ComputeUnknownFieldsSize
extern void *sub_1401bf7c0(void *, int);           // RepeatedPtrField::Get
extern unsigned int sub_1407f16e0(void *);
extern unsigned int sub_140790880(void *);
extern unsigned int sub_1408bdfc0(void *);
extern char *g_1417f0030;

struct Unk { void *p; void *q; };
struct S { void *p; unsigned int size; };
struct M {
    void *vt;  // 0x0
    Unk *unk;  // 0x8
    unsigned int has_bits[1];  // 0x10
    int cached;  // 0x14
    int rep;  // 0x18
    char pad0[4];
    int count;  // 0x20
    char pad1[12];
    void *a;  // 0x30
    void *b;  // 0x38
    void *c;  // 0x40
    bool has_1() const { bool value = (has_bits[0] & 0x2u) != 0; return value; }
    bool has_2() const { bool value = (has_bits[0] & 0x4u) != 0; return value; }
    bool has_3() const { bool value = (has_bits[0] & 0x8u) != 0; return value; }
};
inline unsigned int VS(unsigned int v) { if (v < 0x80) return 1; return sub_140af83c0(v); }
inline unsigned int IS(int v) { if (v < 0) return 10; return VS((unsigned int)v); }
inline unsigned int MS(const S &s) { return VS(s.size) + s.size; }

int sub_1408be0d0(M *m)
{
    int total = 0;
    if (m->has_bits[0] & 0x1feu) {
        if (m->has_1()) {
            void *p = m->a;
            if (!p) p = *(void **)(g_1417f0030 + 0x30);
            unsigned int n = sub_1407f16e0(p);
            total += 1 + VS(n) + n;
        }
        if (m->has_2()) {
            void *p = m->b;
            if (!p) p = *(void **)(g_1417f0030 + 0x38);
            unsigned int n = sub_140790880(p);
            total += 1 + VS(n) + n;
        }
        if (m->has_3()) {
            void *p = m->c;
            if (!p) p = *(void **)(g_1417f0030 + 0x40);
            unsigned int n = sub_1407f16e0(p);
            total += 1 + VS(n) + n;
        }
    }
    total += m->count;
    for (int i = 0; i < m->count; i++) {
        unsigned int n = sub_1408bdfc0(sub_1401bf7c0(&m->rep, i));
        total += n + VS(n);
    }
    if (m->unk && m->unk->q)
        total += sub_140b01e10(&m->unk);
    m->cached = total;
    return total;
}
