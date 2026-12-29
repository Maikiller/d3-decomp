extern void sub_140887800(void*,void*,int,void*,void**);

unsigned char sub_1408c9570(void *p, void *q, void *unused, void **out)
{
    void *old = *out;
    sub_140887800(p,q,0,old,out);
    return old == *out;
}
