typedef struct N N;
typedef struct N { N *c0; N *par; N *c2; char color; char nil; } N_;
typedef struct { N *head; } T;
void sub_140113dd0(T *t, N *w)
{
    N *p = w->c0;
    w->c0 = p->c2;
    if (!p->c2->nil)
        p->c2->par = w;
    p->par = w->par;
    if (w == t->head->par)
        t->head->par = p;
    else if (w == w->par->c2)
        w->par->c2 = p;
    else
        w->par->c0 = p;
    p->c2 = w;
    w->par = p;
}
