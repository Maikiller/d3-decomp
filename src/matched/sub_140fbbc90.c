struct N { void *a; void *b; N *next; };
extern "C" void sub_140175be0(void *);
extern "C" void sub_1402c3ff0(void *, void *);
struct List {
    N *head;
    __forceinline void clear() {
        for (N *n = head; n; ) {
            sub_1402c3ff0(this, n->b);
            N *next = n->next;
            sub_140175be0(n);
            n = next;
        }
    }
};
extern List g_1413ff990;
struct H { ~H(); };
H::~H() { g_1413ff990.clear(); }
