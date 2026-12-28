typedef unsigned __int64 U;
U sub_140c1d950(char *, U, void *);
U sub_140c21a50(char *, U, void *, void *);
U sub_140c21bb0(char *out, U size, void *a, void *b, void *c)
{
    U used = sub_140c1d950(out, size, a);
    return used + sub_140c21a50(used < size ? out + used : out,
                               used < size ? size - used : 0, b, c);
}
