typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
typedef struct { float x, y, z; int w; } V4;
int sub_140834da0(V4 *a, V4 *b)
{
    if (a->w == b->w && a->x == b->x && a->y == b->y && a->z == b->z) return 1;
    return 0;
}
void sub_140834dd0(V4 *a, V4 *b, V4 *o)
{
    V4 d;
    d.x = b->x - a->x;
    d.y = b->y - a->y;
    d.z = b->z - a->z;
    o->x = d.x;
    o->y = d.y;
    o->z = d.z;
}
