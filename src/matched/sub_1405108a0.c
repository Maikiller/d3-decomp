struct E { int type; };
void sub_1405109e0(void *, void *, int *);
void sub_14022a130(void *, E *, void *);
void sub_1405108a0(void *a, E *b, void *c)
{
    int r;
    switch (b->type) {
    case 1:
        r = 1;
        sub_1405109e0(a, c, &r);
        if (!r) return;
    }
    sub_14022a130(a, b, c);
}
