typedef struct { float x, y, z; } V;
typedef struct { char p[0x64]; int c[4]; } S;
typedef struct { int a; V v; char p[0x1a8 - 0x10]; V w; char q[0x1c8 - 0x1b4]; int c[4]; } D;
extern V *sub_14018c7b0(void *, V *, V *);
void sub_1403d6730(S *s, D *d, V *a, V *b, void *q)
{
    V t, u, v;
    V *r;
    t.x = d->v.x - a->x;
    t.y = d->v.y - a->y;
    t.z = d->v.z - a->z;
    r = sub_14018c7b0(q, &u, &t);
    {
        float x = r->x + b->x, y = r->y + b->y, z = r->z + b->z;
        d->v.x = x; d->v.y = y; d->v.z = z;
    }
    d->c[0] = s->c[0];
    d->c[1] = s->c[1];
    d->c[2] = s->c[2];
    d->c[3] = s->c[3];
    r = sub_14018c7b0(q, &v, &d->w);
    d->w = *r;
}
