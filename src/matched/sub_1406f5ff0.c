extern "C" void sub_140188890(void *);
extern "C" void sub_140174030(void *, void *);
extern "C" void sub_140173530(void *);
struct Str {
    char d[0x30];
    ~Str() { sub_140188890(this); }
};
struct Node {
    Str name;
    Node *prev;
    Node *next;
    ~Node() {}
};
struct Pool {
    char d[0x8];
    ~Pool() { sub_140173530(this); }
};
struct sub_1406f5ff0 {
    Node *head;
    Node *tail;
    int size;
    void *alloc;
    Pool pool;
    ~sub_1406f5ff0();
};
sub_1406f5ff0::~sub_1406f5ff0()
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
        sub_140174030(a, n);
    }
}
