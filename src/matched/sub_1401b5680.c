struct O { char p[0x1c]; unsigned n; char q[0x220]; void *x; };
#pragma code_seg(".x")
static __declspec(noinline) int sub_1401b5870(O *o) { return o->x != 0; }
#pragma code_seg()
void sub_1401b4860(O *, void *, void *, int);
void sub_1401b4d00(O *, void *, void *, int);
void sub_1401b5680(O *o, void *b, void *c, void *d, int e)
{
    if (!sub_1401b5870(o)) {
        if (o->n > 1) sub_1401b4860(o, b, d, e);
        else sub_1401b4d00(o, b, d, e);
    }
}
