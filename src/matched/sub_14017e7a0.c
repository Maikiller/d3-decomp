extern void *sub_14017eb00(void *);
extern void sub_14017e480(void *);
void sub_14017e7a0(void **p, void **src)
{
    *p = *src;
    p[1] = sub_14017eb00(*p);
    sub_14017e480(p);
}
