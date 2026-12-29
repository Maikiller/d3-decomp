extern "C" void sub_14017db80(void *);
extern "C" void sub_140264e30(void *);
extern "C" void sub_140175be0(void *);
struct Text { ~Text() { sub_14017db80(this); } };
struct Field { char data[0x10]; ~Field() { sub_140264e30(this); } };
struct Value { void *ptr[2]; Field field; Text text; };
struct Entry { void *key; Value value; };
struct Node { Node *next; Entry entry; };
struct Table { unsigned __int64 count; Node **buckets; };
void sub_140264ab0(Table *p) {
    if (!p->buckets) return;
    for (unsigned __int64 i = 0; i < p->count; ++i) {
        Node *node = p->buckets[i];
        while (node) {
            Node *next = node->next;
            node->~Node();
            sub_140175be0(node);
            node = next;
        }
    }
    sub_140175be0(p->buckets);
    p->buckets = 0;
}
