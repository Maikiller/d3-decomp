extern "C" void f140174030(void* pool, void* n);
struct Node { int x0; int x4; int key; char pad[0x3c]; Node* prev; Node* next; };
struct List {
    Node* head; Node* tail; int count; void* pool;
    void remove(Node* n) {
        if (n->next) {
            if (n->prev) { n->next->prev = n->prev; n->prev->next = n->next; }
            else { n->next->prev = 0; head = n->next; }
        } else {
            if (n->prev) { n->prev->next = 0; tail = n->prev; }
            else { head = 0; tail = 0; }
        }
        count--;
        f140174030(pool, n);
    }
};
struct G { void* x0; void* x8; void* x10; void* x18; List l; };
extern "C" G* g141672a68;
extern "C" void f1403619f0(int k, void* p);
extern "C" void f140360e20(Node* n);
extern "C" void sub_14035d2d0(int k)
{
    f1403619f0(k, g141672a68->x8);
    f1403619f0(k, g141672a68->x10);
    G* g = g141672a68;
    Node* n = g->l.head;
    while (n) {
        Node* cur = n;
        Node*& nx = cur->next;
        n = nx;
        if (cur->key == k) {
            f140360e20(cur);
            g->l.remove(cur);
        }
    }
}
