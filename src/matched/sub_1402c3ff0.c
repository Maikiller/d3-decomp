void sub_140175be0(void *);
typedef struct N { void *a; struct N *r; struct N *l; } N;
static void sub_1402c3ff0(void *t, N *n)
{
    while (n) {
        N *next;
        sub_1402c3ff0(t, n->r);
        next = n->l;
        sub_140175be0(n);
        n = next;
    }
}
#pragma code_seg(".x")
void (*keep)(void *, N *) = sub_1402c3ff0;
