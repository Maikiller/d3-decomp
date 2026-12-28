typedef int T;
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
void sub_1404a6d20(char *t, int v, int flag)
{
    if (v != -1)
        Push((List*)(t + (flag ? 0x158 : 0x180)), v);
}
