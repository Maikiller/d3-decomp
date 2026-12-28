typedef struct O { void (**vt)(struct O *); } O;
typedef struct T { char pad[0x58]; O *a; char pad2[0x130 - 0x60]; O *b; } T;

void sub_1404a1050(T *p)
{
    if (p->a)
        p->a->vt[15](p->a);
    if (p->b)
        p->b->vt[2](p->b);
}
