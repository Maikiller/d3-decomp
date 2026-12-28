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
extern "C" void sub_140367490(List *, char *);
inline List::~List()
{
    while (count) {
        char *node = head;
        head = *(char **)(node + 0x48);
        if (!head)
            tail = 0;
        else
            *(void **)(head + 0x40) = 0;
        sub_140367490(this, node);
    }
}
struct sub_1403639d0 { List list; ~sub_1403639d0(); };
sub_1403639d0::~sub_1403639d0() {}
