typedef struct { int n; char p[0xc]; int flag; char q[0xc]; void *keys; } C;
typedef struct { int type; int a, b; float w; } I;
typedef struct { unsigned char b[4]; } Col;
extern float sub_14057f770(C *c, I *i);
extern float sub_14057f750(C *c, I *i);
extern void sub_14057df60(C *c, float t, float u, float *out);
extern void sub_14057d640(C *c, I *i, float *out);
void sub_14057eea0(C *c, float t, I *info, float *out)
{
    if (c->n == 1 && c->flag == 0) {
        float *k = (float *)c->keys;
        if (*(int *)&k[0] != *(int *)&k[1])
            *out = (k[1] - k[0]) * t + k[0];
        else
            *out = k[0];
    } else {
        float u = sub_14057f770(c, info);
        float w;
        if (info->type == 2 && (w = info->w) > 0.000001f) {
            float a, b;
            sub_14057df60(c, t, u, &a);
            { float v2 = sub_14057f750(c, info); sub_14057df60(c, t, v2, &b); }
            *out = (b - a) * w + a;
        } else {
            sub_14057df60(c, t, u, out);
        }
        sub_14057d640(c, info, out);
    }
}
