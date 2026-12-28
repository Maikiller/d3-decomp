struct V { long long *p; long long n; };
extern "C" void sub_140ae2c00(long long *, long long *);
extern "C" void sub_140ae2cb0(V *v)
{
    if (v) {
        sub_140ae2c00(v->p, v->p + v->n);
        v->n = 0;
    }
}
