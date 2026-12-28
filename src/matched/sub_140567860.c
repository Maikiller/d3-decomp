struct E { char p[0x9c]; int x; };
struct Q { char p[0x18]; E *e; int n; };
void sub_1406feae0(void *, void *, Q **, void *, int, int, void *);
void sub_140567860(void *a, void *b, Q **c, void *d, int e, int f, void *g)
{
    sub_1406feae0(a, b, c, d, e, f, g);
    Q *q = *c;
    for (int i = 0; i < q->n; i++) q->e[i].x = 0;
}
