typedef int (*Check)(void *, void *);
void sub_1408e6590(char *p, char *out)
{
    if ((*(Check **)p)[13](p, out)) *(int *)(out + 0x38) = *(int *)(p + 0xc);
}
