void *sub_140175460(unsigned __int64);
struct Buffer {
    void *data;
    Buffer(unsigned __int64 n) : data(sub_140175460(n)) {}
    ~Buffer();
};
Buffer sub_140bdfc40(unsigned __int64 n) {
    return Buffer(n);
}
