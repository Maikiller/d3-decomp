typedef struct E { char p0[0x10]; unsigned int flags; char p1[4]; void *q; int k; bool B() const { return (flags >> 1) & 1; } } E;
typedef struct S { char p[0x18]; E **data; int n; } S;
void sub_140860590(void*, S*);
void sub_140860390(void*, int, void*);
void sub_140860370(void*, int);
void sub_140860520(void *t, S *s)
{
    E **p, **end;
    sub_140860590(t, s);
    for (p = s->data, end = p + s->n; p != end; ++p) {
        E *e = *p;
        int k = e->k;
        bool f = e->B();
        if (f) sub_140860390(t, k, e->q); else sub_140860370(t, k);
    }
}
