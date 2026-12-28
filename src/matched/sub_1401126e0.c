extern unsigned int (*imp_140fc18f8)(void *);
void sub_140113230(void *, unsigned int);
void sub_140113310(void *);
void sub_1401126e0(void *p, void *q)
{
    unsigned int r = imp_140fc18f8(p);
    sub_140113230(p, r);
    sub_140113310(p);
}
