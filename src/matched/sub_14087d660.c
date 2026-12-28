extern void sub_14087daa0(void *);
extern void sub_14087d6e0(void *);
extern void sub_14087d5f0(void *);
struct A { char c[0xb0]; }; struct B { char c[0x18]; };
struct S { char p[0x10]; int n1, n2; char q[0x38]; A *a; char r[8]; B *b; };
void sub_14087d660(S *s)
{
    int i;
    sub_14087daa0((char *)s + 0x28);
    for (i = 0; i < s->n1; i++) sub_14087d6e0(&s->a[i]);
    for (i = 0; i < s->n2; i++) sub_14087d5f0(&s->b[i]);
}
