class sub_14017b820 {
public:
    char data[40];
    sub_14017b820(void *, void *);
    ~sub_14017b820();
};
struct Node {
    void *next, *owner;
    int refs;
    sub_14017b820 value;
    Node(void **src) : next(0), refs(1), value(src[0], src[1]) {}
};
void *operator new(unsigned __int64) noexcept;

Node *f(void *ctx, void **src)
{
    return new Node(src);
}
