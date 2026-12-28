typedef struct { char p[0x10]; double a; char q[0x10]; double b, c, d, e; } S;
double sub_140166060(double x, double t, S *s)
{
    double d = s->d;
    double r, k, m, n;
    if (d == 0.0) return 146.41;
    t *= 1e+06;
    r = s->a > t ? 1.0 : s->a / t;
    m = s->c / d;
    n = s->e / d;
    k = 1.0;
    if (s->b != 0.0)
        k = x != 0.0 ? s->b / x : 0.0;
    return (1.1 - n) * (k + 0.1) * (1.1 - m) * ((1.1 - r) * 100.0);
}
