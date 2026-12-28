#pragma code_seg(".x")
static __forceinline int bit(unsigned f, int i) { return (unsigned char)(f >> i) & 1; }
#pragma code_seg()
typedef struct { void *a; void *p; unsigned v; int q; } S;
typedef struct { char pad[0x10]; unsigned flags; int pad14; void *p18; int pad20; int idx; unsigned v28; } In;
void sub_14073e100(S *o, const In *in)
{
    S *s = &o[in->idx];
    s->p = in->p18;
    if (bit(in->flags, 3))
        s->v = in->v28;
}
