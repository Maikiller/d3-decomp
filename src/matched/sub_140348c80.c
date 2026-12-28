struct T { int type; int pad[5]; int a; int b; };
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
static __forceinline void Push(List *l, const T &v)
{
    Node *n = New(l);
    n->d = v;
    l->count++;
    n->next = 0;
    n->prev = 0;
    if (l->tail) { l->tail->next = n; n->prev = l->tail; } else l->head = n;
    l->tail = n;
}
extern char *g_14166f0a8;
void sub_140348c80(void *u, int x)
{
    T t;
    t.type = 0xc;
    t.a = x;
    Push((List*)(g_14166f0a8 + 0x62e98), t);
}
