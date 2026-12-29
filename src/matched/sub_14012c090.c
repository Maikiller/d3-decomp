typedef unsigned __int64 u64;
extern "C" void sub_140175be0(void *, int, const char *, int, const char *);
extern "C" void sub_140175470(void *, u64);
extern "C" void sub_14012f270(void *);
extern "C" const char g_140fc6ead[];
struct Str {
    union { char buf[0x10]; void *ptr; };
    u64 size, cap;
    ~Str() {
        if (cap > 0xf)
            sub_140175be0(ptr, 0, g_140fc6ead, 0, g_140fc6ead);
        size = 0; cap = 0xf; buf[0] = 0;
    }
};
struct Sub { ~Sub() { sub_14012f270(this); } };
struct Value { Str name; Sub sub; ~Value() {} };
struct Node { Node *left, *parent, *right; char color, isnil; char pad[6]; Value value; };
extern "C" void sub_14012c090(void *a, void *b, Node *n)
{
    while (!n->isnil) {
        sub_14012c090(a, b, n->right);
        Node *dead = n;
        n = n->left;
        dead->value.~Value();
        sub_140175470(dead, 0x88);
    }
}
