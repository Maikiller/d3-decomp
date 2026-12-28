void sub_14022a360(void *); int sub_1401d5fe0(void *, int);
void sub_1403c4170(char *a, void *b, void *c)
{
    sub_14022a360(a);
    *(float *)(a + 0xb68) = (float)sub_1401d5fe0(c, 0xc0);
    *(float *)(a + 0xb6c) = (float)sub_1401d5fe0(c, 0xc1);
}
