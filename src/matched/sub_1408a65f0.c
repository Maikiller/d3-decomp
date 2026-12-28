struct Node { void *data; Node *prev; Node *next; };
struct List { Node *head; Node *tail; int count; void *pool; };
extern void sub_140174030(void *pool, void *p);
extern void sub_1408a6510(char *pools, void **pp);
void sub_1408a65f0(char *pools, List *l)
{
    while (l->count) {
        Node *n = l->head;
        void *v = n->data;
        l->head = n->next;
        if (!l->head)
            l->tail = 0;
        else
            l->head->prev = 0;
        --l->count;
        sub_140174030(l->pool, n);
        sub_1408a6510(pools, &v);
    }
}
