extern void sub_1401756f0(void *, void *);
extern void sub_1406fcb30(void *, void *);
struct E { char p[0x190]; void *q; };
struct C { char p[0x20]; int n; E *arr; };
void sub_140888bc0(void *a, C *c)
{
    int i;
    for (i = 0; i < c->n; i++) {
        E *arr = c->arr;
        sub_1401756f0(arr[i].q, 0);
        arr[i].q = 0;
    }
    sub_1406fcb30(a, c);
}
