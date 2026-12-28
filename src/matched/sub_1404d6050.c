inline void *operator new(unsigned __int64, void *p) throw() { return p; }
struct Node {
    void *value;
    Node *prev, *next;
    Node() : prev(0), next(0) {}
};
struct List {
    Node *head, *tail; int count; void *pool;
    __forceinline void push(void *v);
};
extern "C" List *g_14146deb0;
extern "C" char *sub_1401757a0(unsigned __int64, int, void *, int);
extern "C" void sub_1404d6290(void *), sub_1401a8ec0(void *);
extern "C" void *sub_140172fc0(void *);
__forceinline void List::push(void *v) {
    Node *node = 0;
    Node *mem = (Node *)sub_140172fc0(pool);
    if (mem) {
        mem->prev = 0;
        mem->next = 0;
        node = mem;
    }
    node->value = v;
    ++count;
    node->next = 0;
    node->prev = 0;
    if (tail) {
        tail->next = node;
        node->prev = tail;
    } else head = node;
    tail = node;
}
extern "C" void *sub_1404d6050(void *ctx, void *heap, unsigned count) {
    char *p = sub_1401757a0(0x130, 0x4, heap, 1);
    *p = 0;
    *(unsigned *)(p + 0x100) = count;
    *(void **)(p + 0x120) = sub_1401757a0((unsigned __int64)count * 0x2b18, 0x80, heap, 0);
    *(int *)(p + 0x104) = 0;
    *(void **)(p + 0x128) = heap;
    sub_1404d6290(p);
    sub_1401a8ec0(p);
    g_14146deb0->push(p);
    return p;
}
