typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { int x,y; } P; typedef struct { P a, b; } R;
R *sub_140b25da0(R *o, R *s, P d)
{
    int x = s->a.x + d.x, y;
    o->b.x = s->b.x;
    y = d.y + s->a.y;
    o->b.y = s->b.y;
    o->a.y = y; o->a.x = x;
    return o;
}
