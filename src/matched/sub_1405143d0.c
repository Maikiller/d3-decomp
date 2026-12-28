void sub_1401e6820(void *a, void *b, void *c);
void *sub_1401d5f30(void *x, int id);
int sub_1401d5fe0(void *x, int id);
void *sub_1401bab30(void *p);
void *sub_140113ee0(void *p);
void sub_1405143d0(char *a, void *b, void *c)
{
    sub_1401e6820(a, b, c);
    *(void **)(a + 0x4a8) = sub_1401bab30(sub_1401d5f30(c, 0x47));
    *(void **)(a + 0x4b0) = sub_140113ee0(sub_1401d5f30(c, 0x48));
    *(int *)(a + 0x4c0) = sub_1401d5fe0(c, 0x45);
}
