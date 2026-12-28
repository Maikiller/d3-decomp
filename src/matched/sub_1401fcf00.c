extern int sub_1401ec070(void *a, void *b);
extern int sub_1401fd530(void *a, void *b, void *c, void *d);
int sub_1401fcf00(char *a, void *b, void *c, void *d)
{
    if ((a[0xc58] & 0x10) && *(int *)(a + 0xb80) == *(int *)(a + 0xb84) && sub_1401ec070(a, b))
        return sub_1401fd530(a, b, c, d);
    return 0;
}
