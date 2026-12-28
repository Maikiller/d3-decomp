struct S { void *p; char *s; };
extern void sub_14017e8c0(struct S *);
extern unsigned __int64 sub_14017e180(struct S *);
extern void sub_14017eaa0(struct S *);
extern void sub_14017e690(struct S *, char *);
struct S *sub_14017dbf0(struct S *a, char *b)
{
    if (!a->p) sub_14017e8c0(a);
    if (b < a->s || b > a->s + sub_14017e180(a) || !sub_14017e180(a)) {
        sub_14017eaa0(a);
        sub_14017e690(a, b);
    }
    return a;
}
