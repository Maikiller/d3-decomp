struct E { int type; };
void sub_140519510(void *, void *, int *);
void sub_1401ebca0(void *, E *, void *);
void sub_140519480(void *a, E *b, void *c)
{
    int r;
    switch (b->type) {
    case 1:
        r = 1;
        sub_140519510(a, c, &r);
        if (!r) return;
    }
    sub_1401ebca0(a, b, c);
}
