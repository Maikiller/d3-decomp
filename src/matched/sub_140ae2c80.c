struct V { long long *p; long long n; };
extern "C" void sub_140ae2ba0(long long *, long long *);
extern "C" void sub_140ae2c80(V *v)
{
    if (v) {
        sub_140ae2ba0(v->p, v->p + v->n);
        v->n = 0;
    }
}
