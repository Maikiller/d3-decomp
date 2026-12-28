typedef union {
    double d; int i; unsigned u; __int64 i64; unsigned __int64 u64;
    struct { char pad[14]; unsigned short flags; } f;
} V;
double sub_140b4fd00(V *v)
{
    if (v->f.flags & 0x200) return v->d;
    if (v->f.flags & 0x20) return v->i;
    if (v->f.flags & 0x40) return v->u;
    if (v->f.flags & 0x80) return (double)v->i64;
    return (double)v->u64;
}
