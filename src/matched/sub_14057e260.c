typedef struct { float v, t; } K2;
typedef struct { int n; char p[0x1c]; K2 *k; } C2;
extern int sub_14057da40(C2 *c, float t);
void sub_14057e260(C2 *c, float t, float *out)
{
    int i = sub_14057da40(c, t);
    float v = c->k[i].v;
    if (i == c->n - 1) {
        *out = v;
    } else {
        *out = (t - c->k[i].t) / (c->k[i+1].t - c->k[i].t) * (c->k[i+1].v - v) + v;
    }
}
