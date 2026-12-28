void sub_1407425c0(x);
void *sub_1401bf7c0(void*, int);
void sub_14073e100(void*, void*);
struct A { char arr[8]; int n; };
struct S { char pad[0x18]; struct A a; };
void sub_14073e090(void *x, struct S *s, int f)
{
    int i, n;
    if (f)
        sub_1407425c0(x);
    n = s->a.n;
    for (i = 0; i < n; i++)
        sub_14073e100(x, sub_1401bf7c0(&s->a, i));
}
