extern void sub_14017fa50(void *, int);
extern void sub_140172f30(void *);
void sub_14017f310(void **p)
{
    p += 2;
    sub_14017fa50(p, 0);
    sub_140172f30(p + 2);
    *p = 0;
}
