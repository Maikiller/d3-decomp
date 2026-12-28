typedef struct N { void *vt; int type; struct N *next; } N;
extern N *g_1417f0090;
N *sub_1408c0700(int type, N *prev)
{
    N *p = g_1417f0090;
    if (prev) p = prev->next;
    while (p) {
        if (p->type == type) break;
        p = p->next;
    }
    return p;
}
