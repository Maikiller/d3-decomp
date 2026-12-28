struct E { char p[0x20]; };
struct Tag {};
struct V { E *d; unsigned __int64 n; };
E *mv(E*, E*, E*); void ds(E*, E*, Tag);
void sub_140502160(V *v, unsigned i) {
    E *r = mv(v->d + i + 1, v->d + v->n, v->d + i);
    ds(r, v->d + v->n, Tag());
    --v->n;
}
