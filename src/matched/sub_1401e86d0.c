typedef unsigned __int64 size_t;
extern "C" unsigned sub_140175420(void *);
extern "C" void *sub_140175460(size_t);
extern "C" void sub_140175470(void *, size_t);
extern "C" void sub_1401e8cd0(void *, void *, void *);
struct sub_1401e7350 {
    static void *operator new(size_t n) { return sub_140175460(n); }
    static void operator delete(void *p, size_t n) { sub_140175470(p, n); }
    sub_1401e7350(void **);
    char d[0x268];
};
struct Node { Node *next; void *value; };
struct Table {
    unsigned mask; char pad[0xc]; Node **b;
    bool has(void *key) {
        for (Node *n = b[sub_140175420(key) & mask]; n; n = n->next)
            if (n->value == key)
                return true;
        return false;
    }
};
extern "C" Table *g_141497158;
extern "C" void *sub_1401e86d0(void **pp) { void *key=*pp; unsigned h = sub_140175420(key) & g_141497158->mask; Node **b = g_141497158->b; for (Node *n = b[h]; n; n = n->next) if (n->value == key) return 0;
    sub_1401e7350 *o = new sub_1401e7350(pp);
    Node *node = (Node *)sub_140175460(0x10);
    *(int *)node = 0;
    node->value = o;
    sub_1401e8cd0(g_141497158, *pp, node);
    return o;
}
