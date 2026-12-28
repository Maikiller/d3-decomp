typedef struct { float x0, y0, x1, y1; } R;
typedef struct { float x, y; } V;
typedef struct { char p[0xc80]; R r; char q[0x12108 - 0xc90]; int circ; } S;
extern float sub_140eabfa0(R *);
int sub_1403616f0(S *s, V *p)
{
    R *r = &s->r;
    if (s->circ) {
        R t = *r;
        float h = sub_140eabfa0(r);
        float dy = (t.y1 + t.y0) * 0.5f - p->y;
        float dx = (t.x1 + t.x0) * 0.5f - p->x;
        return !(dy * dy + dx * dx > h * h * 0.25f);
    }
    if (p->x < r->x0 || p->x > r->x1 || p->y < r->y0 || p->y > r->y1)
        return 0;
    return 1;
}
