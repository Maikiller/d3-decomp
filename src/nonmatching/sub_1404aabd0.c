extern "C" void f140174030(void* pool, void* n);
struct Node { char pad[0x70]; Node* prev; Node* next; };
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
struct G { void* a; List* l; };
extern "C" G* g1416c6058;
extern "C" Node* f1404ab2c0(void);
extern "C" void sub_1404aabd0(void)
{
    Node* n = f1404ab2c0();
    if (n) g1416c6058->l->remove(n);
}
