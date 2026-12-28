int sub_14024d0e0(void *, void *);
int sub_1403bff70(void *, int *, void *);
int sub_14024cf60(void *a, int *b, void *c)
{
    if (*b == 1 && sub_14024d0e0(a, c)) return 1;
    return sub_1403bff70(a, b, c);
}
