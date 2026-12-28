extern int sub_1401fba30(void *, int);

void sub_1401f8ab0(char *p, int *x, int *y)
{
    *x = sub_1401fba30(p, *(int *)(p + 0xb80));
    *y = sub_1401fba30(p, *(int *)(p + 0xb84));
}
