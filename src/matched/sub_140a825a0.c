extern "C" void sub_140175be0(void *);
struct Elem { char d[0x18]; };
extern "C" void sub_140a817e0(Elem *, Elem *, bool);
struct Name {
    void *ptr; __int64 len, cap;
    ~Name() noexcept(false) { if (cap >= 0) sub_140175be0(ptr); }
};
struct Value { Name name; };
struct Node { Node *left; Node *right8; Node *next; Value value; };
struct Tree;
struct Root {
    Node *root;
    char pad[0x18];
    void sub_140a73870(Node *);
    ~Root() noexcept(false) {
        Node *n = root;
        while (n) {
            sub_140a73870(n->right8);
            Node *next = n->next;
            n->value.~Value();
            sub_140175be0(n);
            n = next;
        }
    }
};
struct Tree { Root impl; };
inline void destroy_range(Elem *a, Elem *b) { bool t; sub_140a817e0(a, b, t); }
struct Vec {
    Elem *p; unsigned __int64 n; __int64 cap;
    ~Vec() noexcept(false) {
        destroy_range(p, p + n);
        if (cap >= 0) {
            sub_140175be0(p);
            p = 0;
        }
    }
};
struct sub_140a825a0 {
    Tree tree;
    Vec vec;
    ~sub_140a825a0() noexcept(false);
};
sub_140a825a0::~sub_140a825a0() noexcept(false) {}
