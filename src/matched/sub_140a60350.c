struct Alloc {};
extern "C" bool sub_140113ef0(const Alloc &, const Alloc &);
struct List;
extern "C" void sub_140a5efc0(List *, void *, List *);
struct Header {
    unsigned __int64 *parent;
    Header *left;
    Header *right;
    Header() : parent(0), left(this), right(this) {}
};
struct Base {
    Header header;
    Base() {}
    ~Base();
};
struct List : Base {
    unsigned __int64 size;
    List(List &other);
    void swap(List &other) {
        Header t = header;
        header = other.header;
        other.header = t;
        size = other.size;
        other.size = 0;
        if (!size) {
            header.right = &header;
            header.left = &header;
        } else {
            unsigned __int64 *root = header.parent;
            *root = (unsigned __int64)this | (*(unsigned *)root & 1);
        }
        other.header.right = &other.header;
        other.header.left = &other.header;
    }
};

List::List(List &other) : size(0) {
    Alloc a;
    if (sub_140113ef0(a, a))
        sub_140a5efc0(this, other.header.left, &other);
    else
        swap(other);
}
