extern "C" char g_140fcd0f0[];
extern "C" void *sub_140175bf0(unsigned __int64, const char *, int);
extern "C" void sub_1405e1c40(void *, void *);
__forceinline void *operator new(unsigned __int64 n, const char *f, int l) { void *p = sub_140175bf0(n, f, l); __assume(p != 0); return p; }
void operator delete(void *, const char *, int);
struct T { char d[0xa0]; T(void *src) { sub_1405e1c40(this, src); } };
struct Node { Node *next; Node *prev; T v; Node(void *src) : v(src) {} };
struct List { Node *head; __int64 x8; __int64 count; };
extern "C" void sub_1405f8130(List *l, void *src)
{
    Node *n = new (g_140fcd0f0, 0x34) Node(src);
    n->next = l->head;
    n->prev = (Node *)l;
    l->head = n;
    n->next->prev = n;
    l->count++;
}
