extern "C" char *g_1416f15a0;
extern "C" void sub_1401204a0(void *);
extern "C" void sub_1401204b0(void *);
extern "C" unsigned sub_140175420(void *);
struct Lock { void *m; Lock(void *p) : m(p) { sub_1401204a0(m); } ~Lock() { sub_1401204b0(m); } };
struct Node { Node *next; void *key; void *a; void *val; };
struct Tab { unsigned mask; int pad[3]; Node **b; };
struct Map {
    __forceinline Node *Find(void *key) {
        Tab *t = (Tab *)((char *)this + 0x2f48); unsigned h = sub_140175420(key) & t->mask; Node **b = t->b; for (Node *n = b[h]; n; n = n->next) if (n->key == key) return n;
        return 0;
    }
};
extern "C" void *sub_1406dde20(void *key)
{
    Lock l(g_1416f15a0 + 0x2fc8);
    Node *n = ((Map *)g_1416f15a0)->Find(key);
    return n ? n->val : 0;
}
