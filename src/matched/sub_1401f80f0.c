extern "C" void sub_14017db80(void *);
extern "C" void sub_1401f9740(void *, void *);
extern "C" void sub_1401f8c60(void *);
struct Str {
    char d[0x18];
    ~Str() { sub_14017db80(this); }
};
struct Node {
    Str name;
    Node *prev;
    Node *next;
    ~Node() {}
};
struct Pool {
    char d[0x8];
    ~Pool() { sub_1401f8c60(this); }
};
struct sub_1401f80f0 {
    Node *head;
    Node *tail;
    int size;
    void *alloc;
    Pool pool;
    ~sub_1401f80f0();
};
sub_1401f80f0::~sub_1401f80f0()
{
    while (size) {
        Node *n = head;
        head = n->next;
        if (!head)
            tail = 0;
        else
            head->prev = 0;
        --size;
        void *a = alloc;
        n->~Node();
        sub_1401f9740(a, n);
    }
}
