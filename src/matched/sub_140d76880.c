typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { char p0[0x18]; int u, v; char p1[0x10]; } Pt;
void sub_140d76880(Pt *p1, Pt *p2, Pt *ref)
{
    Pt *p;
    int delta = ref->u - ref->v;
    if (delta == 0)
        return;
    for (p = p1; p < ref; p++)
        p->u = p->v + delta;
    for (p = ref + 1; p <= p2; p++)
        p->u = p->v + delta;
}
