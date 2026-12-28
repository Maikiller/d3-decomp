// sub_140749380 - ByteSize: repeated message (tag de 1 byte) + unknown fields
extern unsigned int sub_140af83c0(unsigned int);      // VarintSize32 fallback
extern int sub_140b01e10(void *);                     // ComputeUnknownFieldsSize
extern void *sub_1401bf7c0(void *, int);              // RepeatedPtrField::Get
extern unsigned int sub_140748da0(void *);
typedef struct { void *p; void *q; } Unk;
typedef struct {
    void *vt;            // 0x00
    Unk *unk;            // 0x08
    int f10;             // 0x10
    int cached_size;     // 0x14
    int rep;             // 0x18
    int pad1c;
    int count;           // 0x20
} Msg;


int sub_140749380(Msg *m)
{
    int total = m->count;
    int i;
    for (i = 0; i < m->count; i++) {
        unsigned int n = sub_140748da0(sub_1401bf7c0(&m->rep, i));
        total += n + (n < 0x80 ? 1 : sub_140af83c0(n));
    }
    if (m->unk && m->unk->q)
        total += sub_140b01e10(&m->unk);
    m->cached_size = total;
    return total;
}
