int sub_140113ee0(void *, void *);
int sub_1401ea630(void *, int *, void *);
int sub_140514b00(void *a, int *b, void *c)
{
    if (*b == 1 && sub_140113ee0(a, c)) return 1;
    return sub_1401ea630(a, b, c);
}
