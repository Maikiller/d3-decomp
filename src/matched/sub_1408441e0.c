// sub_1408441e0 - protobuf ByteSize: opcionais por has_bits + repeated message + unknown fields
extern unsigned int sub_140af83c0(unsigned int);   // VarintSize32 fallback
extern int sub_140b01e10(void *);                  // ComputeUnknownFieldsSize
extern void *sub_1401bf7c0(void *, int);           // RepeatedPtrField::Get
extern unsigned int sub_140844ae0(void *);
extern unsigned int sub_140843ef0(void *);
extern int sub_140af8400(unsigned long long);   // VarintSize64 fallback

extern char *g_1417a8900;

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
    char pad1[16];
    unsigned int c;  // 0x34
    long long b;  // 0x38
    unsigned int d;  // 0x40
    unsigned int e;  // 0x44
    unsigned int f;  // 0x48
    unsigned int g;  // 0x4c
    void *h;  // 0x50
    bool has_0() const { bool value = (has_bits[0] & 0x1u) != 0; return value; }
    bool has_2() const { bool value = (has_bits[0] & 0x4u) != 0; return value; }
    bool has_3() const { bool value = (has_bits[0] & 0x8u) != 0; return value; }
    bool has_4() const { bool value = (has_bits[0] & 0x10u) != 0; return value; }
    bool has_5() const { bool value = (has_bits[0] & 0x20u) != 0; return value; }
    bool has_6() const { bool value = (has_bits[0] & 0x40u) != 0; return value; }
    bool has_7() const { bool value = (has_bits[0] & 0x80u) != 0; return value; }
    bool has_8() const { bool value = (has_bits[0] & 0x100u) != 0; return value; }
    bool has_9() const { bool value = (has_bits[0] & 0x200u) != 0; return value; }
};
inline unsigned int VS(unsigned int v) { if (v < 0x80) return 1; return sub_140af83c0(v); }
inline unsigned int IS(int v) { if (v < 0) return 10; return VS((unsigned int)v); }
inline unsigned int MS(const S &s) { return VS(s.size) + s.size; }

int sub_1408441e0(M *m)
{
    int total = 0;
    if (m->has_bits[0] & 0xffu) {
        if (m->has_0()) {
            total += 2;
        }
        if (m->has_2()) {
            total += 1 + sub_140af8400(m->b);
        }
        if (m->has_3()) {
            total += 2 + VS(m->c);
        }
        if (m->has_4()) {
            total += 2 + VS(m->d);
        }
        if (m->has_5()) {
            total += 2 + VS(m->e);
        }
        if (m->has_6()) {
            total += 2 + VS(m->f);
        }
        if (m->has_7()) {
            total += 2 + VS(m->g);
        }
    }
    if (m->has_bits[0] & 0xff00u) {
        if (m->has_8()) {
            total += 6;
        }
        if (m->has_9()) {
            void *p = m->h;
            if (!p) p = *(void **)(g_1417a8900 + 0x50);
            unsigned int n = sub_140844ae0(p);
            total += 2 + VS(n) + n;
        }
    }
    total += m->count;
    for (int i = 0; i < m->count; i++) {
        unsigned int n = sub_140843ef0(sub_1401bf7c0(&m->rep, i));
        total += n + VS(n);
    }
    if (m->unk && m->unk->q)
        total += sub_140b01e10(&m->unk);
    m->cached = total;
    return total;
}
