struct E { int type; };
void sub_14022bbd0(void *, void *, int *);
void sub_1401fa0e0(void *, E *, void *);
void sub_14022a130(void *a, E *b, void *c)
{
    int r;
    switch (b->type) {
    case 1:
        r = 1;
        sub_14022bbd0(a, c, &r);
        if (!r) return;
    }
    sub_1401fa0e0(a, b, c);
}
