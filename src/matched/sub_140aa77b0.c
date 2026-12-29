struct Node {
    Node *parent;
    Node *left;
    Node *right;
};
struct Tree {
    Node *root;
    Node *lm;
    Node *rm;
    __int64 size;
    void sub_140aade60();
    Node *sub_140aad1e0(Node *, void *);
    Tree &sub_140aa77b0(const Tree &o);
};
Tree &Tree::sub_140aa77b0(const Tree &o)
{
    if (this != &o) {
        sub_140aade60();
        if (o.root) {
            root = sub_140aad1e0(o.root, this);
            Node *p = root;
            while (p->left)
                p = p->left;
            lm = p;
            Node *q = root;
            while (q->right)
                q = q->right;
            rm = q;
            size = o.size;
        }
    }
    return *this;
}
