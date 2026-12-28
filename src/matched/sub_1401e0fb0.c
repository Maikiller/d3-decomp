typedef struct Node { void *value; struct Node *prev, *next; } Node;
typedef struct { Node *head, *tail; unsigned count; void *pool; } List;
extern void sub_140174030(void *, Node *);
void sub_1401e0fb0(List *p) {
    while (p->count) {
        Node *node = p->head;
        p->head = node->next;
        if (!p->head) p->tail = 0;
        else p->head->prev = 0;
        --p->count;
        sub_140174030(p->pool, node);
    }
    p->pool = 0;
}
