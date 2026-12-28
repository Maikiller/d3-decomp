typedef struct { union { float f; int i; unsigned u; } v; char pad[0x1c]; int type; } V;
__int64 sub_140188df0(const V *p)
{
    if ((unsigned)(p->type - 1) > 3)
        return (__int64)p->v.f;
    return p->v.u;
}
