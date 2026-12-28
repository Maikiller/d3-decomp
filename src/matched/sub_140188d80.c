typedef struct { union { float f; int i; unsigned u; } v; char pad[0x1c]; int type; } V;
int sub_140188d80(const V *p)
{
    if ((unsigned)(p->type - 1) > 3)
        return (int)p->v.f;
    return p->v.i;
}
