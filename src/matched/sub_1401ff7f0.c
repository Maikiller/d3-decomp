struct N { struct N *next; };
extern void sub_140175be0(void *);
struct H { unsigned __int64 n; struct N **b; };
void sub_1401ff7f0(struct H *h)
{
    unsigned __int64 i;
    if (!h->b) return;
    i = 0;
    if (h->n > 0) {
        do {
            struct N *p = h->b[i];
            if (p) do { struct N *q = p->next; sub_140175be0(p); p = q; } while (p);
        } while (++i < h->n);
    }
    sub_140175be0(h->b);
    h->b = 0;
}
