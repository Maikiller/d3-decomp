typedef struct { int a, b, c, d; } P;
void sub_140b22870(P *b, P *e)
{
    P *p;
    for (p = b; p != e; p++) { p->a=0; p->c=0; p->b=0; p->d=0; }
}
