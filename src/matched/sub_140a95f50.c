typedef unsigned __int64 u64;
void *sub_140175bf0(u64, const char *, int);
inline void *operator new(u64, void *p) { return p; }
struct Str {
    char *data; u64 len; u64 cap; char buf[0x10];
    ~Str() noexcept(false);
    Str(const Str &o) { sub_14017b820(o.data, o.len); }
    void sub_14017b820(const char *, u64);
};
struct Pair {
    Str key; u64 value;
    Pair(const Pair &o) : key(o.key), value(o.value) {}
};
inline void construct(Pair *dst, const Pair &src) { new (dst) Pair(src); }
struct Node {
    Node(const Pair &src) : kv(src) {}
    u64 parent;
    Node *left, *right;
    Pair kv;
};
extern "C" char g_140fcd0f0[];
Node *sub_140a95f50(void *tree, Node *src, u64 parent) {
    if (!src)
        return 0;
    Node *n = (Node *)sub_140175bf0(0x48, g_140fcd0f0, 0x34);
    new (n) Node(src->kv);
    n->parent = (*(int *)src & 1) | parent;
    n->left = sub_140a95f50(tree, src->left, (u64)n);
    n->right = sub_140a95f50(tree, src->right, (u64)n);
    return n;
}
