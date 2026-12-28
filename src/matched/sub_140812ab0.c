// sub_140812ab0 - protobuf ByteSize: opcionais por has_bits + repeated message + unknown fields
extern unsigned int sub_140af83c0(unsigned int);   // VarintSize32 fallback
extern int sub_140b01e10(void *);                  // ComputeUnknownFieldsSize
extern void *sub_1401bf7c0(void *, int);           // RepeatedPtrField::Get
extern unsigned int sub_1408129f0(void *);
extern unsigned int sub_140811e20(void *);
extern char *g_1417a3c50;
extern int sub_140af8400(unsigned long long);   // VarintSize64 fallback

struct Unk { void *p; void *q; };
struct S { void *p; unsigned int size; };
struct M {
    void *vt;  // 0x0
    Unk *unk;  // 0x8
    unsigned int has_bits[1];  // 0x10
    int cached;  // 0x14
    void *a;  // 0x18
    int rep;  // 0x20
    char pad0[4];
    int count;  // 0x28
    char pad1[12];
    long long b;  // 0x38
    unsigned int c;  // 0x40
    bool has_0() const { bool value = (has_bits[0] & 0x1u) != 0; return value; }
    bool has_2() const { bool value = (has_bits[0] & 0x4u) != 0; return value; }
    bool has_3() const { bool value = (has_bits[0] & 0x8u) != 0; return value; }
};
inline unsigned int VS(unsigned int v) { if (v < 0x80) return 1; return sub_140af83c0(v); }
inline unsigned int IS(int v) { if (v < 0) return 10; return VS((unsigned int)v); }
inline unsigned int MS(const S &s) { return VS(s.size) + s.size; }

int sub_140812ab0(M *m)
{
    int total = 0;
    if (m->has_bits[0] & 0xffu) {
        if (m->has_0()) {
            void *p = m->a;
            if (!p) p = *(void **)(g_1417a3c50 + 0x18);
            unsigned int n = sub_1408129f0(p);
            total += 1 + VS(n) + n;
        }
        if (m->has_2()) {
            unsigned long long z = ((unsigned long long)m->b << 1) ^ (m->b >> 63);
            total += 1 + sub_140af8400(z);
        }
        if (m->has_3()) {
            total += 1 + VS(m->c);
        }
    }
    total += m->count;
    for (int i = 0; i < m->count; i++) {
        unsigned int n = sub_140811e20(sub_1401bf7c0(&m->rep, i));
        total += n + VS(n);
    }
    if (m->unk && m->unk->q)
        total += sub_140b01e10(&m->unk);
    m->cached = total;
    return total;
}
