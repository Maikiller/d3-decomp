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
extern "C" void sub_1404a32e0(List *, char *);
inline List::~List()
{
    while (count) {
        char *node = head;
        head = *(char **)(node + 0x20);
        if (!head)
            tail = 0;
        else
            *(void **)(head + 0x18) = 0;
        sub_1404a32e0(this, node);
    }
}
struct sub_14049f860 { List list; ~sub_14049f860(); };
sub_14049f860::~sub_14049f860() {}
