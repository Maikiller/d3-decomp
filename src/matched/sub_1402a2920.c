void sub_140175be0(void *);
struct Item { char data[0x98]; };
struct sub_14051f680 { ~sub_14051f680(); };
struct Value {
    Item item;
    sub_14051f680 tail;
};
struct Pair { void *key; Value value; ~Pair() {} };
struct Node { Node *next; Pair value; };
struct sub_1402a2920 {
    unsigned __int64 count;
    Node **buckets;
    ~sub_1402a2920();
};
sub_1402a2920::~sub_1402a2920() {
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
