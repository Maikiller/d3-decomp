extern void sub_14072fb00(void *p, void (*cb)(int *, int), void *ctx);

void sub_1407d3750(char *a, void (*cb)(int *, int), void *ctx)
{
    int *p = (int *)(a + 0xa0);
    if (*p != -1)
        cb(p, 0);
    if (*(void **)(a + 0xb0))
        sub_14072fb00(*(void **)(a + 0xb0), cb, ctx);
}
