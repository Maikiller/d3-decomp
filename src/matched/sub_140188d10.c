typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
typedef struct { char pad[0x18]; char *arr; } A;
typedef struct { union { float f; int i; u32 u; __int64 q; u64 uq; } v; char pad[0x18]; int type; } V;
char *sub_140188d10(A *a, int i)
{
    return a->arr + (__int64)i * 192;
}
float sub_140188d20(const V *p)
{
    switch (p->type) {
    case 1: return (float)p->v.i;
    case 2: return (float)p->v.u;
    case 3: return (float)p->v.q;
    case 4: return (float)p->v.uq;
    }
    return p->v.f;
}
