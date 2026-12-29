struct sub_140173ed0 {
    sub_140173ed0(void *, void *, void *, int);
    ~sub_140173ed0();
};
struct Result {
    sub_140173ed0 value;
    Result(void *a, void *b, void *c, int d) : value(a, b, c, d) {}
    ~Result();
};

extern "C" Result sub_140173ff0(void *a, void *b, void *c, int d) {
    return Result(a, b, c, d);
}
