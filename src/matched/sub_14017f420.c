extern void sub_14017f860(void *);
extern void sub_140173530(void *);
extern void sub_14017fa50(void *, int);
extern void sub_140172f30(void *);
void sub_14017f420(void **p)
{
    sub_14017f860(p);
    sub_140173530(p + 9);
    p += 2;
    sub_14017fa50(p, 0);
    sub_140172f30(p + 2);
    *p = 0;
}
