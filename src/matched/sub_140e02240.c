typedef struct O O;
struct O { void (**v)(O *, int); int ref; };
void sub_140e02240(O **pp)
{
    O *p = *pp;
    if (p && (p->ref -= 1) == 0)
        p->v[0](p, 1);
}
