void sub_140c43350(void *, void *, const char *);
void sub_140c63bc0(void *);

void sub_140c63a00(char *p, void *ctx)
{
    sub_140c43350(ctx, p, "destroy");
    sub_140c63bc0(*(void **)(p + 0x10));
}
