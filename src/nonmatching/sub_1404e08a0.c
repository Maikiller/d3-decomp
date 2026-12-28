struct T { char c[16]; };
struct Node { T d; Node *prev, *next; };
struct List { Node *head, *tail; int count; void *pool; };
void *sub_140172fc0(void*);
static __forceinline Node *New(List *l)
{
    Node *n = 0;
    Node *p = (Node*)sub_140172fc0(l->pool);
    if (p) { p->prev = 0; p->next = 0; n = p; }
    return n;
}
static __forceinline void Push(List *l, T v)
{
    Node *n = New(l);
    n->d = v;
    l->count++;
    n->next = 0;
    n->prev = 0;
    if (l->tail) { l->tail->next = n; n->prev = l->tail; } else l->head = n;
    l->tail = n;
}
extern char *g_1416f5250;
void sub_1404e08a0(T *e)
{
    Push(*(List**)(g_1416f5250 + 0xb78), *e);
}
