typedef struct { unsigned char c[4]; } C;
typedef struct { int mode; int a, b, c; int flag; int pad[3]; C *tab; } Cv;
extern float ev(void *s, void *q);
extern void look(void *s, float t, float u, C *out);
extern float ev2(void *s, void *q);
extern void post(void *s, void *q, C *out);
typedef struct { int type; int p[2]; float w; } Q;
void f(Cv *s, float t, Q *q, C *out) {
    float u;
    if (s->mode == 1 && s->flag == 0) {
        C *tab = s->tab;
        if (*(unsigned *)&tab[0] != *(unsigned *)&tab[1]) {
            int k = (int)(t * 256.0f);
            out->c[0] = (unsigned char)(tab[0].c[0] + (((tab[1].c[0] - tab[0].c[0]) * k) >> 8));
            out->c[1] = (unsigned char)(tab[0].c[1] + (((tab[1].c[1] - tab[0].c[1]) * k) >> 8));
            out->c[2] = (unsigned char)(tab[0].c[2] + (((tab[1].c[2] - tab[0].c[2]) * k) >> 8));
            out->c[3] = (unsigned char)(tab[0].c[3] + (((tab[1].c[3] - tab[0].c[3]) * k) >> 8));
        } else
            *(unsigned *)out = *(unsigned *)&tab[0];
        return;
    }
    u = ev(s, q);
    if (q->type == 2 && q->w > 0.0f) {
        C a, b;
        int k, i;
        look(s, t, u, &a);
        look(s, t, ev2(s, q), &b);
        k = (int)(q->w * 256.0f);
        for (i = 0; i < 4; i++)
            out->c[i] = (unsigned char)(a.c[i] + (((b.c[i] - a.c[i]) * k) >> 8));
    } else
        look(s, t, u, out);
    post(s, q, out);
}
