struct Tag {};
struct Entry { char data[0x30]; };
void sub_140467150(Entry *, Entry *, Tag);
extern "C" void sub_140175be0(void *);
extern "C" void sub_1409353b0(void *);
struct Base {
    char data[0x20];
    ~Base() { sub_1409353b0(this); }
};
struct Owner : Base {
    Entry *entries;
    __int64 count, capacity;
    ~Owner() {
        sub_140467150(entries, entries + count, Tag());
        if (capacity >= 0) {
            sub_140175be0(entries);
            entries = 0;
        }
    }
};
extern "C" void sub_1406b9f00(Owner *p)
{
    p->~Owner();
}
