typedef struct { float x, y, t; } K3;
typedef struct { int n; char p[0x1c]; K3 *k; } C3;
extern int sub_14057d9e0(C3 *c, float t);
void sub_14057dda0(C3 *c, float t, float *a, float *b)
{
    int i = sub_14057d9e0(c, t);
    K3 *k = c->k;
    if (i == c->n - 1) {
        *(int *)a = *(int *)&k[i].x;
        *b = k[i].y;
    } else {
        float s = (t - k[i].t) / (k[i+1].t - k[i].t);
        *a = (k[i+1].x - k[i].x) * s + k[i].x;
        *b = (k[i+1].y - k[i].y) * s + k[i].y;
    }
}
