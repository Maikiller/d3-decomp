extern void sub_14017b410(void *, void *, void *, void *);
void **sub_1401794e0(void **p, void **src, void *arg)
{
    p[0] = p[1] = p[2] = 0;
    p[3] = src[3];
    sub_14017b410(p[3], p, src, arg);
    return p;
}
