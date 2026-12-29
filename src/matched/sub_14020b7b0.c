extern "C" void sub_140175be0(void *);
struct Text {
    char *data;
    __int64 length, capacity;
    char buffer[0x10];
    ~Text() noexcept(false) { if (capacity >= 0) sub_140175be0(data); }
};
struct Pair { Text first, second; };
struct Node { Node *next; Pair value; };
static __forceinline void destroy(Node *n) { n->~Node(); sub_140175be0(n); }
struct Map { unsigned __int64 count; Node **buckets; };
extern "C" void sub_14020b7b0(Map *m) {
    if (m->buckets) {
        for (unsigned __int64 i = 0; i < m->count; i++) {
            for (Node *n = m->buckets[i]; n;) {
                Node *next = n->next;
                destroy(n);
                n = next;
            }
        }
        sub_140175be0(m->buckets);
        m->buckets = 0;
    }
}
