typedef __int64 s64;
typedef struct { int a[4]; unsigned char b; char p[3]; float m, v; } A;
static __forceinline unsigned char bit(unsigned f, int b) { return (f >> b) & 1; }
void sub_140923720(A *a, s64 dt, float *o, unsigned *s)
{
    unsigned f = s[4];
    if (bit(f, 11)) {
        if (dt > 0) {
            float k = bit(f, 12) ? *(float *)&s[20] * a->m : a->v;
            o[3] = (float)dt * 1e-06f * k + o[3];
        }
        if (a->b) {
            float lim = (float)s[19];
            o[3] = o[3] < lim ? o[3] : lim;
        }
    }
}
