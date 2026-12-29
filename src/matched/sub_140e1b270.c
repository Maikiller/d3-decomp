struct sub_140934650 {
    char data[0x28];
    sub_140934650(const sub_140934650 &);
    ~sub_140934650();
};
struct Record {
    void *first;
    struct Fields {
        sub_140934650 value;
        void *last;
        Fields(void *const &b, const sub_140934650 &src) : value(src), last(b) {}
    } fields;
    Record(void *const &a, void *const &b, const sub_140934650 &src)
        : first(a), fields(b, src) {}
    Record(const Record &);
    ~Record();
};
Record sub_140e1b270(void *const &a, void *const &b, void *, const sub_140934650 &src) {
    return Record(a, b, src);
}
