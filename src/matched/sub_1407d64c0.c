void sub_140113190(void *);
struct E { char p[0xb0]; int x; char q[0x4c]; };
struct Q { char p[8]; int n; E *e; };
struct P { char p[0x18]; Q *q; };
struct B { char p[0x18]; P *m; };
void sub_1407d64c0(void *a, B *b)
{
    sub_140113190(a);
    P *p = b->m;
    if (p) { Q *q = p->q; if (q) for (int i = 0; i < q->n; i++) q->e[i].x = 0; }
}
