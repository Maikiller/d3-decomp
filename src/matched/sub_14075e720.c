struct S { int a; unsigned x : 27; unsigned f : 1; };
struct S *sub_140761c60(void);
int sub_14075e720(void)
{
    struct S *p = sub_140761c60();
    if (!p)
        return 0;
    return p->f;
}
