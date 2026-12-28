typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct O O; typedef struct { void *a; u64 (*m)(O*); } VT; struct O { VT *v; };
u64 sub_140b21d40(char *c)
{
    O *o = *(O**)(c+0x48);
    return o->v->m(o);
}
