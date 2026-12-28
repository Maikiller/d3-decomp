extern int sub_1402985c0(void *);
extern void *sub_1402980f0(void *, int);
extern void sub_140207770(void *, void *, void *, int, int);
extern void sub_1402984f0(void *, void *);
void *sub_140297c40(void *a, void *b, void *c, int d, int e, int f)
{
    void *o;
    if (!sub_1402985c0(a)) return 0;
    o = sub_1402980f0(a, f);
    sub_140207770(o, b, c, d, e);
    sub_1402984f0(a, o);
    return o;
}
