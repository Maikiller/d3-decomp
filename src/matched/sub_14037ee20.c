typedef struct Node { void *val; struct Node *prev; struct Node *next; } Node;
typedef struct { char pad0[8]; Node *head; Node *tail; int count; char pad1[4]; void *pool; char pad2[0x58-0x28]; } List;
extern Node *sub_140172fc0(void *pool);

void sub_14037ee20(List *lists, void *val, int idx)
{
    List *l = &lists[idx];
    Node *n = 0;
    Node *t = sub_140172fc0(l->pool);
    if (t) {
        t->prev = 0;
        n = t;
        t->next = 0;
    }
    n->val = val;
    l->count++;
    n->next = 0;
    n->prev = 0;
    if (l->tail) {
        l->tail->next = n;
        n->prev = l->tail;
    } else {
        l->head = n;
    }
    l->tail = n;
}
