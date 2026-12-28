typedef struct { float f[36]; } T;
typedef struct { int pad[2]; int b, c, a; T t; int z, v; } S;
void sub_140522c10(S *s, int a, int b, int c, int v, T *t)
{
    s->a = a;
    s->b = b;
    s->c = c;
    s->t = *t;
    s->z = 0;
    s->v = v;
}
