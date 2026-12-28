typedef struct { int type; float a, b; } S;
extern int sub_14057d020(void *p, int type, float *out);
int sub_14057d450(S *s, void *p, float *out)
{
    float v;
    *out = 1.0f;
    if (sub_14057d020(p, s->type, &v)) {
        *out = (s->b - s->a) * v + s->a;
        return 1;
    }
    return 0;
}
