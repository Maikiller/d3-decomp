char sub_140112180(void *, void *, void *, void **, int, int);
char sub_140111f40(void *);
char sub_140112140(void *a, void *b, void *c, int d, int e)
{
    void *o;
    char r = sub_140112180(a, b, c, &o, d, e);
    if (r) sub_140111f40(o);
    return r;
}
