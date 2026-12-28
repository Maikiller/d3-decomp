struct sub_140223c90 {
    char data[32];
    sub_140223c90(void *);
    ~sub_140223c90();
};
struct Node {
    void *next, *owner;
    int refs;
    sub_140223c90 value;
    Node(void **src) : next(0), refs(1), value(src) {}
};
void *operator new(unsigned __int64) noexcept;

Node *f(void *ctx, void **src)
{
    return new Node(src);
}
