void sub_1401124a0(void *);
void sub_1401756f0(void *, int);
void sub_140eac810(void **p)
{
    sub_1401124a0(*p);
    sub_1401756f0(*p, 0);
    *p = 0;
}
