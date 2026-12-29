struct Tag {};
struct Entry { char data[0x28]; };
void sub_140178e20(Entry *, Entry *, Tag);
extern "C" { void sub_140175be0(void *); void sub_140aa71a0(void *); }
struct Array {
    Entry *entries;
    __int64 count, capacity;
    ~Array() {
        sub_140178e20(entries, entries + count, Tag());
        if (capacity >= 0) {
            sub_140175be0(entries);
            entries = 0;
        }
    }
};
struct MemberBase { ~MemberBase() { sub_140aa71a0(this); } };
struct Member : MemberBase {};
struct sub_140aa7530 { Array items; Member member; ~sub_140aa7530(); };
sub_140aa7530::~sub_140aa7530() {}
