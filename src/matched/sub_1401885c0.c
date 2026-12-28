struct Str { char d[0x20]; ~Str(); };
struct A { virtual void v0(); virtual void v1(); virtual void v2(); virtual Str v3(); };
void sub_14017dba0(void *, const Str &);
void sub_1401885c0(A *a, void *b, void *c, void *d)
{
    sub_14017dba0(d, a->v3());
}
