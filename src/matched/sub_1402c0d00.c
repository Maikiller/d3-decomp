typedef struct { int x, y, z; } Vector;
extern void sub_1402c4520(Vector *);

void sub_1402c0d00(const Vector *src)
{
    Vector v;
    v.x = src->x;
    v.y = src->y;
    v.z = src->z;
    sub_1402c4520(&v);
}
