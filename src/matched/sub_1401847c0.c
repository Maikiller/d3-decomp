typedef struct { unsigned short type; unsigned short pad[3]; int v; char buf[0x2fc]; int n; int pad2; void *ptr; } S;
S *sub_1401847c0(S *p, unsigned short type)
{
    p->type = type;
    p->n = 0;
    p->ptr = &p->v;
    if (type >= 0x13)
        p->v = 0;
    return p;
}
