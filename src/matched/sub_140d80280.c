typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { void *base; int size; } CR;
typedef struct { char p0[0x240]; int numFDefs; char p1[0xc]; int numIDefs; char p2[0xc]; int maxFunc; int maxIns; char p3[0x18]; CR t[3]; } E;
typedef struct { char p0[0x88]; int numFDefs; char p1[0xc]; int numIDefs; char p2[0xc]; int maxFunc; int maxIns; CR t[3]; } S;
int sub_140d80280(E *e, S *s)
{
    int i;
    s->numFDefs = e->numFDefs;
    s->numIDefs = e->numIDefs;
    s->maxFunc = e->maxFunc;
    s->maxIns = e->maxIns;
    for (i = 0; i < 3; i++)
        s->t[i] = e->t[i];
    return 0;
}
