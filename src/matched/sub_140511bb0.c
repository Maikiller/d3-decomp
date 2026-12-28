void A(void *o);
void B(void *o);
int F1(void *o, void *x);
int F4(void *o, int *t, void *x);
int sub_140511bb0(void *o, int *t, void *x)
{
    switch (*t) {
    case 5:
        A(o);
        break;
    case 4:
        B(o);
        break;
    case 1: {
        int r = F1(o, x);
        if (r) return r;
        break;
    }
    }
    return F4(o, t, x);
}
