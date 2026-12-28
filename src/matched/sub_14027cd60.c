extern float sub_140c7440a(float);
typedef struct { int a; unsigned n; int b; float v; } S;
void sub_14027cd60(S *s, unsigned i)
{
    float f = (float)i;
    s->v = sub_140c7440a(f * 0.5235988f) * (1.0f - f / (float)s->n) * -5.0f;
}
