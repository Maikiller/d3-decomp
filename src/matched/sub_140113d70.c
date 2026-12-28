typedef struct N N;
typedef struct N { N *c0; N *par; N *c2; char color; char nil; } N_;
typedef struct { N *head; } T;
void sub_140113d70(T *t, N *w)
{
    N *p = w->c2;
    w->c2 = p->c0;
    if (!p->c0->nil)
        p->c0->par = w;
    p->par = w->par;
    if (w == t->head->par)
        t->head->par = p;
    else if (w == w->par->c0)
        w->par->c0 = p;
    else
        w->par->c2 = p;
    p->c0 = w;
    w->par = p;
}
