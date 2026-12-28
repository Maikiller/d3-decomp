struct S { void *p; void *s; };
extern int sub_14017e8f0(struct S *);
extern void sub_14017e690(struct S *, void *);
extern void sub_14017e5c0(struct S *, void *);
struct S *sub_14017ddb0(struct S *a, void *b)
{
    if (sub_14017e8f0(a)) {
        if (b != a->s) sub_14017e690(a, b);
        return a;
    }
    sub_14017e5c0(a, b);
    return a;
}
