typedef struct { int n; char p[0xc]; int flag; char q[0xc]; void *keys; } C;
typedef struct { int type; int a, b; float w; } I;
typedef struct { unsigned char b[4]; } Col;
extern float sub_14057f650(C *c, I *i);
extern float sub_14057f750(C *c, I *i);
extern void sub_14057e2f0(C *c, float u, float *out, void *h);
extern void sub_14057e260(C *c, float u, float *out);
extern void sub_14057d640(C *c, I *i, float *out);
void sub_14057e930(C *c, I *info, float *out, void *h)
{
    if (c->n == 1 && c->flag == 0) {
        *(int *)out = *(int *)c->keys;
    } else {
        float u = sub_14057f650(c, info);
        if (info->type == 2 && !(0.000001f >= info->w)) {
            float a, b;
            sub_14057e2f0(c, u, &a, h);
            { float v2 = sub_14057f750(c, info); sub_14057e260(c, v2, &b); }
            *out = (b - a) * info->w + a;
        } else {
            sub_14057e2f0(c, u, out, h);
        }
        sub_14057d640(c, info, out);
    }
}
