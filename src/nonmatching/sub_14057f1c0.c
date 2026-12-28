typedef struct { float x, y, z; } V;
typedef struct { int mode; int a, b, c; int flag; int pad[3]; V *tab; } Cv;
typedef struct { int type; int p[2]; float w; } Q;
extern float ev(void *s, void *q);
extern void look(void *s, float t, float u, V *out);
extern float ev2(void *s, void *q);
extern void post(void *s, void *q, float *out);
extern void gen(void *s, float t, V *out);
void f(Cv *s, float t, Q *q, V *out) {
    float u;
    if (s->mode == 1 && s->flag == 0) {
        V *tab = s->tab;
        if (*(int *)&tab[0].x == *(int *)&tab[1].x && *(int *)&tab[0].y == *(int *)&tab[1].y && *(int *)&tab[0].z == *(int *)&tab[1].z)
            *out = tab[0];
        else
            gen(s, t, out);
        return;
    }
    u = ev(s, q);
    if (q->type == 2 && q->w > 0.0f) {
        V a, b;
        float w;
        look(s, t, u, &a);
        look(s, t, ev2(s, q), &b);
        w = q->w;
        out->x = (b.x - a.x) * w + a.x;
        out->y = (b.y - a.y) * w + a.y;
        out->z = (b.z - a.z) * w + a.z;
    } else
        look(s, t, u, out);
    post(s, q, &out->x);
    post(s, q, &out->y);
    post(s, q, &out->z);
}
