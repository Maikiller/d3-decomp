typedef struct { float x, y, z; } V3;
typedef struct { V3 c, e; } Box;
#define MN(a,b) ((a) < (b) ? (a) : (b))
#define MX(a,b) ((a) > (b) ? (a) : (b))
__forceinline void sub(V3 *o, const V3 *a, const V3 *b) { o->x = a->x - b->x; o->y = a->y - b->y; o->z = a->z - b->z; }
__forceinline void add(V3 *o, const V3 *a, const V3 *b) { o->x = a->x + b->x; o->y = a->y + b->y; o->z = a->z + b->z; }
void sub_140eab4f0(const Box *b, V3 *mn, V3 *mx)
{
    V3 p, q;
    sub(&p, &b->c, &b->e);
    add(&q, &b->c, &b->e);
    mn->x = MN(q.x, p.x); mn->y = MN(q.y, p.y); mn->z = MN(q.z, p.z);
    mx->x = MX(q.x, p.x); mx->y = MX(q.y, p.y); mx->z = MX(q.z, p.z);
}
