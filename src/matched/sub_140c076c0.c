typedef struct { char p[0x38]; unsigned a; int q; unsigned b; unsigned c; } S;
double sub_140c076c0(S *s, double *w)
{
    unsigned b = s->b, a;
    if (b && (a = s->a) != 0) {
        double c = (double)s->c;
        return c / (double)a * w[1] + c / (double)b * w[2] + c * w[3] * 9.3132257461547852e-10;
    }
    return 0.0;
}
