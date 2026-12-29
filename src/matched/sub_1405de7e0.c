struct Entry {
    char data[0x30];
    Entry(const Entry &);
    Entry &operator=(const Entry &);
    ~Entry();
};
typedef bool (*Less)(const Entry *, const Entry *);
void sub_1405de7e0(Entry *first, Entry *last, Less less) {
    for (Entry *it = first + 1; it != last; ++it) {
        Entry *pos = it;
        Entry tmp(*it);
        while (pos != first && less(&tmp, pos - 1)) {
            *pos = *(pos - 1);
            --pos;
        }
        *pos = tmp;
    }
}
