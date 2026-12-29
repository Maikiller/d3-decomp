void sub_140175be0(void *);
struct Item { char data[0x10]; };
struct sub_1407487a0 { ~sub_1407487a0(); };
struct Value {
    Item item;
    sub_1407487a0 tail;
};
struct Pair { void *key; Value value; ~Pair() {} };
struct Node { Node *next; Pair value; };
struct sub_1407677a0 {
    unsigned __int64 count;
    Node **buckets;
    ~sub_1407677a0();
};
sub_1407677a0::~sub_1407677a0() {
    if (buckets) {
        for (unsigned __int64 i = 0; i < count; ++i) {
            Node *node = buckets[i];
            while (node) {
                Node *next = node->next;
                node->~Node();
                sub_140175be0(node);
                node = next;
            }
        }
        sub_140175be0(buckets);
        buckets = 0;
    }
}
