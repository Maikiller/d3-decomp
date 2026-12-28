struct S { void *p; };
extern void sub_14017e8c0(struct S *);
extern void sub_14017eaa0(struct S *);
extern void sub_14017e7a0(struct S *, struct S *);
struct S *sub_14017dba0(struct S *a, struct S *b)
{
    if (!a->p) sub_14017e8c0(a);
    if (a->p != b->p) {
        sub_14017eaa0(a);
        sub_14017e7a0(a, b);
    }
    return a;
}
