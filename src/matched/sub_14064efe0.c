struct sub_140785e70 {
    void *ptr;
    sub_140785e70(void *);
    ~sub_140785e70();
};
struct Result {
    int tag;
    sub_140785e70 value;
    Result(int t, void *q) : tag(t), value(q) {}
};
Result sub_14064efe0(int t, void *q) {
    return Result(t, q);
}
