typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;
typedef __int64 i64;typedef unsigned __int64 u64;
typedef struct V { u8 (**vt)(void); } V;
typedef u8 (*FN)(void *, u64, u64, u64);
typedef struct { u8 p[0x50]; struct { FN *vt; } *o; } S;
u8 sub_140133d20(S *s, u64 *r, u64 x)
{
    if (s->o)
        return s->o->vt[1](s->o, x, r[0], r[1]);
    return 0;
}
