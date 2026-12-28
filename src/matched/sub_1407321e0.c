extern unsigned int sub_140189c10(void *);
typedef struct { char p[0x20]; float lo; int a; float hi; int b; unsigned char fl; } P;
void sub_1407321e0(void *u, float *out, P *p, void *r)
{
    if (p->fl & 0x10) {
        float lo = p->lo, hi = p->hi;
        *out = (float)sub_140189c10(r) * 2.3283064e-10f * (hi - lo) + lo;
    } else {
        *out = (float)sub_140189c10(r) * 1.4629181e-09f;
    }
}
