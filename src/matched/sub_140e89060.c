typedef struct N { struct N *next; } N;
typedef struct { N *head, *free; void *a, *b, *c; } L;
void sub_140e89060(L *l)
{
    N *n = l->head;
    if (l->free == 0) {
        l->free = n;
    } else {
        while (n) {
            N *nx = n->next;
            n->next = l->free;
            l->free = n;
            n = nx;
        }
    }
    l->head = 0; l->c = 0; l->b = 0; l->a = 0;
}
