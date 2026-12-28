struct Pool { ~Pool(); };
extern "C" void sub_140173530(Pool *);
inline Pool::~Pool() { sub_140173530(this); }
struct List {
    char *head, *tail;
    unsigned count;
    char extra[0xc];
    Pool pool;
    ~List();
};
extern "C" void sub_140533d30(List *, char *);
inline List::~List()
{
    while (count) {
        char *node = head;
        head = *(char **)(node + 0x60);
        if (!head)
            tail = 0;
        else
            *(void **)(head + 0x58) = 0;
        sub_140533d30(this, node);
    }
}
struct sub_140530ce0 { List list; ~sub_140530ce0(); };
sub_140530ce0::~sub_140530ce0() {}
