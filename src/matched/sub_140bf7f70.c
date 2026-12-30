struct sub_140b78120 { void *fields[3]; ~sub_140b78120(); };
struct sub_140bf8590 : sub_140b78120 {
    sub_140bf8590(const sub_140bf8590 &);
};
struct Entry : sub_140bf8590 {
    int id, index, type;
    void *data;
    bool active;
    void *owner;
    double weight;
    int group, order;
};
struct Compare { bool reverse; };
extern "C" void sub_140bf7ce0(Entry *, __int64, __int64, const Entry &, Compare);
extern "C" void sub_140bf7f70(Entry *first, Entry *last, Compare compare) {
    const __int64 count = last - first;
    if (count < 2) return;
    __int64 hole = (count >> 1) - 1;
    for (;;) {
        Entry value(static_cast<Entry &&>(first[hole]));
        sub_140bf7ce0(first, hole, count, value, compare);
        if (hole == 0) return;
        --hole;
    }
}
