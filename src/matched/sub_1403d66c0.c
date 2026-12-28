typedef struct { float x, y, z; } V;
typedef struct { char p[0x64]; int c[4]; } S;
typedef struct { int a; V v; char p[0x1c8 - 0x10]; int c[4]; } D;
void sub_1403d66c0(S *s, D *d, V *a, V *b)
{
    float *p = &d->v.x;
    float x = p[0] - a->x, y = p[1] - a->y, z = p[2] - a->z;
    x += b->x; y += b->y; z += b->z;
    p[0] = x; p[1] = y; p[2] = z;
    d->c[0] = s->c[0];
    d->c[1] = s->c[1];
    d->c[2] = s->c[2];
    d->c[3] = s->c[3];
}
