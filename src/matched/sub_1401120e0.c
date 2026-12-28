char sub_140112050(void *, void *, void **, void *, int, int);
char sub_140111f40(void *);
char sub_1401120e0(void *a, void *b, void *c)
{
    void *o;
    char r = sub_140112050(a, b, &o, c, 0, 0);
    if (r) sub_140111f40(o);
    return r;
}
