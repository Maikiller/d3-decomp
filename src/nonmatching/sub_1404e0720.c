extern "C" void f140174030(void* pool, void* n);
struct G { char pad[0xb78]; struct List* list; };
extern "C" G* g1416f5250;
struct Node { int key; int pad[3]; Node* prev; Node* next; };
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
extern "C" void sub_1404e0720(int k)
{
    List* l = g1416f5250->list;
    Node* next;
    for (Node* n = l->head; n; n = next) {
        next = n->next;
        if (n->key == k) l->remove(n);
    }
}
