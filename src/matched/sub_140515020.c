void sub_1401fa720(void *); unsigned sub_1401d5fe0(void *, int);
void sub_140515020(char *a, void *b, void *c)
{
    unsigned v;
    sub_1401fa720(a);
    v = sub_1401d5fe0(c, 0x86);
    *(unsigned *)(a + 0xaa0) = v > 3 ? 0 : v;
    *(unsigned *)(a + 0xaa4) = sub_1401d5fe0(c, 0xc6);
}
