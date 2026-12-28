// sub_140790040 - ByteSize: repeated message (tag de 1 byte) + unknown fields
extern unsigned int sub_140af83c0(unsigned int);      // VarintSize32 fallback
extern int sub_140b01e10(void *);                     // ComputeUnknownFieldsSize
extern void *sub_1401bf7c0(void *, int);              // RepeatedPtrField::Get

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


int sub_140790040(Msg *m)
{
    int total = m->count;
    int i;
    for (i = 0; i < m->count; i++) {
        char *e = (char *)sub_1401bf7c0(&m->rep, i);
        unsigned int vs = (*(unsigned int *)(e + 8) < 0x80 ? 1 : sub_140af83c0(*(unsigned int *)(e + 8)));
        total += *(int *)(e + 8) + vs;
    }
    if (m->unk && m->unk->q)
        total += sub_140b01e10(&m->unk);
    m->cached_size = total;
    return total;
}
