extern "C" void* f140172fc0(void* pool);
struct Node { int key; Node* prev; Node* next; };
struct List {
    Node* head; Node* tail; int count; void* pool;
    Node* find(int k) { for (Node* n = head; n; n = n->next) if (n->key == k) return n; return 0; }
    Node* alloc() { Node* n = 0; Node* p = (Node*)f140172fc0(pool); if (p) { p->prev = 0; n = p; p->next = 0; } return n; }
    void push(int k) {
        Node* n = alloc();
        n->key = k;
        count++;
        n->next = 0;
        n->prev = 0;
        if (tail) { tail->next = n; n->prev = tail; }
        else head = n;
        tail = n;
    }
};
struct A { char pad[0x478]; List l; };
extern "C" A* f140772380(void);
extern "C" void sub_140771d80(int k)
{
    A* a = f140772380();
    if (!a->l.find(k))
        a->l.push(k);
}
