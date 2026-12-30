extern "C" void sub_140175be0(void *);
typedef unsigned __int64 u64;
struct Leaf { Leaf *next; void operator delete(void *p) { sub_140175be0(p); } };
struct Inner {
    u64 count; Leaf **buckets;
    __forceinline void clear() {
        if (buckets) {
            for (u64 i = 0; i < count; i++) {
                Leaf *n = buckets[i];
                while (n) { Leaf *next = n->next; sub_140175be0(n); n = next; }
            }
            sub_140175be0(buckets);
            buckets = 0;
        }
    }
    ~Inner() { clear(); }
};
struct Map { Inner t; ~Map() {} };
struct Pair { void *key; Map t; ~Pair() {} };
struct Node { Node *next; Pair v; ~Node() {} };
struct Outer { u64 count; Node **buckets; };
extern "C" void sub_14090fca0(Outer *self) {
    if (self->buckets) {
        for (u64 i = 0; i < self->count; i++) {
            Node *n = self->buckets[i];
            while (n) { Node *next = n->next; n->~Node(); sub_140175be0(n); n = next; }
        }
        sub_140175be0(self->buckets);
        self->buckets = 0;
    }
}
