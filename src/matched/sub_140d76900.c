int sub_140d76940(void *, void *, int, unsigned, unsigned);
void sub_140d76900(void *p, void *q, unsigned char *a, unsigned char *b)
{
    *(int *)(b + 0x8) = *(int *)(a + 0x8) +
        sub_140d76940(p, q, *(int *)(b + 0x4) - *(int *)(a + 0x4), a[0xc], b[0xc]);
}
