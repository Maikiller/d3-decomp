struct sub_140a8b550 {
    sub_140a8b550(void*, void*);
    ~sub_140a8b550();
};
struct Source {
    void *a, *b;
    sub_140a8b550 copy();
};
sub_140a8b550 Source::copy() {
    return sub_140a8b550(a, b);
}
