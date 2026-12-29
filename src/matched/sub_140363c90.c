extern "C" void sub_140174030(void *, void *);
struct N { char d[0x170]; N *prev; N *next; };
struct L {
    N *head, *tail; int count; void *alloc;
    void pop() { N *n = head; head = n->next; if (!head) tail = 0; else head->prev = 0; --count; sub_140174030(alloc, n); }
    ~L() { while (count) pop(); }
};
struct M { L list; ~M() {} };
struct sub_140363c90 { char pad[0x10]; M m; ~sub_140363c90(); };
sub_140363c90::~sub_140363c90() {}
