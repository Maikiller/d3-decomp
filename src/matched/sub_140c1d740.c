void sub_140b78250(void *);
int sub_1401790b0(void *, int);

int sub_140c1d740(void **p)
{
    void *q = *p;
    if (q != p) {
        sub_140b78250(q);
        return sub_1401790b0(q, 0);
    }
    return 0;
}
