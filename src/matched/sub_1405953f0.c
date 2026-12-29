extern "C" void sub_140174030(void *, void *);
struct Node { char p[0x100]; Node *next; Node *prev; };
struct List { Node *tail, *head; int count; void *alloc; };
extern "C" Node *sub_1405953f0(List *l, Node *n)
{
    Node *p = n->prev;
    Node *q = n->next;
    if (p) {
        if (q) {
            p->next = n->next;
            n->next->prev = n->prev;
        } else {
            p->next = 0;
            l->tail = n->prev;
        }
    } else {
        if (q) {
            q->prev = 0;
            l->head = n->next;
        } else {
            l->head = 0;
            l->tail = 0;
        }
    }
    --l->count;
    sub_140174030(l->alloc, n);
    return p;
}
