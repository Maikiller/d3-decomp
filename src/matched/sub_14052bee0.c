#pragma code_seg(".x")
static __forceinline int bit(unsigned f, int i) { return (unsigned char)(f >> i) & 1; }
#pragma code_seg()
typedef struct { union { unsigned d; unsigned long long q; } u; int type; unsigned extra; } Out;
typedef struct { char pad[0x10]; unsigned flags; int pad14; unsigned d18; unsigned d1c; unsigned long long q20; unsigned d28; } In;
void sub_14052bee0(Out *out, const In *in)
{
    if (bit(in->flags, 0)) {
        out->u.d = in->d18;
        out->type = 0;
    } else if (bit(in->flags, 2)) {
        out->u.q = in->q20;
        out->type = 2;
    } else if (bit(in->flags, 1)) {
        out->u.d = in->d1c;
        out->type = 1;
    }
    if (bit(in->flags, 3))
        out->extra = in->d28;
}
