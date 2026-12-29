extern "C" void sub_140175be0(void *);
struct Str {
    void *data;
    __int64 size;
    __int64 cap;
    ~Str() {
        if (cap >= 0)
            sub_140175be0(data);
    }
};
struct Entry {
    char head[0x18];
    Str name;
    char tail[0x20];
};
extern "C" void sub_140471a50(Entry *first, Entry *last) {
    for (; first != last; ++first)
        first->~Entry();
}
