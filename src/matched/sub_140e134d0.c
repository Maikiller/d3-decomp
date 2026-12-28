typedef unsigned __int64 u64;
typedef struct { char p[0x18]; u64 a, b; } K;
typedef struct N { struct N *next; char p[0x18]; K *x; K *y; K *z; } N;
typedef struct { char p[0x18]; K *x; K *y; K *z; } Ky;
extern Ky *gd;
#define D(v, m) ((v) ? (v) : gd->m)
N *sub_140e134d0(void *unused, N *n, Ky *k)
{
    N *prev = n;
    n = n->next;
    while (n) {
        K *a, *b;
        a = D(n->y, y); b = D(k->y, y);
        if (b->a == a->a && b->b == a->b) {
            a = D(n->z, z); b = D(k->z, z);
            if (b->a == a->a && b->b == a->b) {
                a = D(n->x, x); b = D(k->x, x);
                if (b->a == a->a && b->b == a->b) break;
            }
        }
        prev = n;
        n = n->next;
    }
    return prev;
}
