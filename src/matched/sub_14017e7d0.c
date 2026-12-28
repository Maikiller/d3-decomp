extern void sub_14017e710(void *, const char *, int);
extern void sub_14017e8c0(void *);
void sub_14017e7d0(int *p, const char *src, int n)
{
    p[4] = 0;
    if (n && src && *src) sub_14017e710(p, src, n);
    else sub_14017e8c0(p);
}
