struct Base { ~Base(); };
struct Node : Base {
    Node *prev, *next;
    Node();
    ~Node();
    void sub_140bed810();
};
Node::Node() : prev(this), next(this) {
    sub_140bed810();
}
