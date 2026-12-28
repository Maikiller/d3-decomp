typedef struct { float x, y, z, r; } Sph;
typedef struct N { char p[0x18]; struct N *next; } N;
int sub_140eb3c10(void *, Sph *, N *, void *);
N *sub_140eb4300(void *ctx, N *n, void *s)
{
    if (n) {
        for (;;) {
            Sph *c = (Sph *)n->next;
            Sph t;
            float r;
            if (!c) break;
            t.x = c->x;
            t.y = c->y;
            r = c->r;
            t.z = c->z;
            t.r = r;
            if (sub_140eb3c10(ctx, &t, n, s) && !(t.r >= r)) break;
            n = (N *)c;
        }
        return n;
    }
    return 0;
}
