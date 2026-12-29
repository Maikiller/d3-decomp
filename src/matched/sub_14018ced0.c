extern "C" void sub_140174030(void *, void *), sub_140173530(void *);
struct Node { void *a; Node *prev; Node *next; };
struct L { Node *head; Node *tail; int count; void *pool; char rest[8]; };
extern "C" void sub_14018ced0(L *l) {
    while (l->count) {
        Node *n = l->head;
        Node *nx = n->next;
        l->head = nx;
        if (!nx) l->tail = 0;
        else nx->prev = 0;
        l->count--;
        sub_140174030(l->pool, n);
    }
    l->pool = 0;
    sub_140173530(l->rest);
}
