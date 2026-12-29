extern "C" void sub_14095a2d0(void *), sub_140175be0(void *);
struct Inner { ~Inner() { sub_14095a2d0(this); } };
struct Member {
    Inner i;
    ~Member() {}
};
struct Node {
    Node *next;
    Member m;
};
struct Table {
    unsigned __int64 count;
    Node **buckets;
    void f();
};
extern "C" void sub_14060b2a0(Table *t) {
    if (t->buckets) {
        for (unsigned __int64 i = 0; i < t->count; ++i) {
            Node *n = t->buckets[i];
            while (n) {
                Node *next = n->next;
                n->~Node();
                sub_140175be0(n);
                n = next;
            }
        }
        sub_140175be0(t->buckets);
        t->buckets = 0;
    }
}
