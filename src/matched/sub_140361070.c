typedef struct { float x, y; } V;
typedef struct { float a, b, c, d; } R;
extern float sub_140eac2e0(V *);
extern float sub_140eabfa0(V *);
void sub_140361070(R *o, R *in, V *s)
{
    float w = sub_140eac2e0(s);
    float h = sub_140eabfa0(s);
    o->a = (in->a - s->x) / w;
    o->c = (in->c - s->x) / w;
    o->b = (in->b - s->y) / h;
    o->d = (in->d - s->y) / h;
}
