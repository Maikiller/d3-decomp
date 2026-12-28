struct Node { Node *next; void *key; void *val; };
struct Map { unsigned mask; unsigned pad[3]; Node **tab; };
extern unsigned hashp(void *p);
extern void mem_free(void *p, int n);
extern void map_erase(Map *m, void *k);
extern Map *g_map;
struct Val { void *a; void *b; };
static __forceinline Node *get(Map *m, void *k) {
    for (Node *n = m->tab[hashp(k) & m->mask]; n; n = n->next)
        if (n->key == k) return n;
    return 0;
}
struct Base { virtual ~Base(); char pad[0x58]; void *key; };
struct Der : Base { virtual ~Der(); };
Der::~Der() {
    void *k = key;
    Node *n = get(g_map, k);
    if (n) {
        Val *v = (Val *)n->val;
        map_erase(g_map, k);
        v->b = 0;
        mem_free(v, 0x10);
    }
}
