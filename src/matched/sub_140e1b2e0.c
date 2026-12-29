struct sub_140934b00 {
    char data[0x30];
    sub_140934b00(const sub_140934b00 &);
    ~sub_140934b00();
};
struct Record {
    void *first;
    struct Fields {
        sub_140934b00 value;
        void *last;
        Fields(void *const &b, const sub_140934b00 &src) : value(src), last(b) {}
    } fields;
    Record(void *const &a, void *const &b, const sub_140934b00 &src)
        : first(a), fields(b, src) {}
    Record(const Record &);
    ~Record();
};
Record sub_140e1b2e0(void *const &a, void *const &b, void *, const sub_140934b00 &src) {
    return Record(a, b, src);
}
