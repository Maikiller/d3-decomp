typedef struct D { char p[0x18]; int a; int b; } D;
typedef struct N { struct N *next; char p[0x18]; D *t; int v; int h; } N;
typedef struct { char p[0x18]; D *t; int v; int h; } Ky;
extern char *gdef;
N *sub_1405f6ba0(N *n, N *prev, Ky *k)
{
    n = prev->next;
    while (n) {
        if (k->h == n->h) {
            D *a = n->t ? n->t : *(D **)(gdef + 0x18);
            D *b = k->t ? k->t : *(D **)(gdef + 0x18);
            if (b->a == a->a && b->b == a->b && k->v == n->v)
                break;
        }
        prev = n;
        n = n->next;
    }
    return prev;
}
