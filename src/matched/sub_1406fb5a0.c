typedef unsigned __int64 u64;
extern "C" char *sub_1401757a0(u64, int, const char *, int);
extern "C" void sub_1406fcbd0(void *);
extern "C" void sub_1401a8ec0(void *);
extern "C" void *sub_140172fc0(void *);
struct Node {
    void *value; Node *prev; Node *next;
    Node() : prev(0), next(0) {}
    static void *operator new(u64, void *a) throw() { return sub_140172fc0(a); }
};
struct List {
    Node *head, *tail; int count; void *alloc;
    __forceinline void push(void *v) {
        Node *n = 0;
        Node *m = (Node *)sub_140172fc0(alloc);
        if (m) { m->prev = 0; m->next = 0; n = m; }
        n->value = v;
        count++;
        n->next = 0;
        n->prev = 0;
        if (tail) {
            tail->next = n;
            n->prev = tail;
        } else
            head = n;
        tail = n;
    }
};
extern "C" List *g_14146deb0;
extern "C" char *sub_1406fb5a0(void *self, const char *name, unsigned cap)
{
    char *p = sub_1401757a0(0x130, 4, name, 1);
    *p = 0;
    *(unsigned *)(p + 0x100) = cap;
    *(char **)(p + 0x120) = sub_1401757a0((u64)cap << 5, 0x80, name, 0);
    *(int *)(p + 0x104) = 0;
    *(const char **)(p + 0x128) = name;
    sub_1406fcbd0(p);
    sub_1401a8ec0(p);
    g_14146deb0->push(p);
    return p;
}
