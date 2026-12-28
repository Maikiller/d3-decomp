struct T {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    char p0[0x30-8]; void *a30; char b38[0xa88-0x38];
    T(void *, void **, void **);
};
extern "C" void sub_1401ba4e0(void *, void *, void *);
void *sub_1403c3bd0(void *out, void *x, void *c, void *d)
{
    void *l[2];
    l[0] = d;
    l[1] = c;
    T *p = new T(x, &l[1], &l[0]);
    p->v17();
    sub_1401ba4e0(out, p->a30, p->b38);
    return out;
}
