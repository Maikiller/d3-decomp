typedef struct N { struct N *next; } N;
typedef struct { N *head; void *pad; unsigned long long count; } L;
N *sub_140eb9fe0(L *l, unsigned long long i)
{
    N *p;
    if (i >= l->count) return 0;
    p = l->head;
    if (!p) return 0;
    while (i) { p = p->next; i--; }
    return p;
}
