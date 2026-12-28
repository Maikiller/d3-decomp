extern "C" void* f140172fc0(void* pool);
struct Node { void* a; long long b; Node* prev; Node* next; };
struct List {
    Node* head; Node* tail; int count; void* pool;
    Node* alloc() { Node* n = 0; Node* p = (Node*)f140172fc0(pool); if (p) { p->prev = 0; n = p; p->next = 0; } return n; }
    void push(void* x, long long y) {
        Node* n = alloc();
        n->a = x; n->b = y;
        count++;
        n->next = 0;
        n->prev = 0;
        if (tail) { tail->next = n; n->prev = tail; }
        else head = n;
        tail = n;
    }
};
struct A { char pad[0x60]; List l; char pad2[0xbc - 0x80]; int xbc; int pad3; int xc4; int xc8; };
extern "C" void sub_1405640a0(A* a, void* x, long long y)
{
    if (a->xc4 && a->l.count > 0) {
        a->l.tail->b += y;
        return;
    }
    a->l.push(x, y);
    a->xc8 = 0x78;
    a->xc4 = 1;
    a->xbc = 1;
}
