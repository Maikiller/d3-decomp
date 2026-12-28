typedef struct { long l, t, r, b; } RC;
typedef struct D D;
typedef struct { char p0[0x1c8]; void (*SetRS)(D*, int, unsigned); char p1[0x258 - 0x1d0]; void (*SetSR)(D*, const RC*); } VT;
struct D { VT* vt; };
void sub_140388510(char* t, int a, const RC* r)
{
    (*(D**)(t + 0x4c8))->vt->SetRS(*(D**)(t + 0x4c8), 0xae, a);
    if (a) {
        RC rc;
        rc.l = r->l; rc.t = r->t; rc.r = r->r; rc.b = r->b;
        (*(D**)(t + 0x4c8))->vt->SetSR(*(D**)(t + 0x4c8), &rc);
    }
}
