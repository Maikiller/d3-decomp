struct sub_140b780c0 { ~sub_140b780c0(); };
struct Link {
    Link *next, *prev;
    ~Link() {
        prev->next = next;
        next->prev = prev;
        next = prev = this;
    }
};
struct Entry : sub_140b780c0 {
    void *data;
    Link link;
    ~Entry();
};
#define sub_140b7c190 Entry::~Entry
sub_140b7c190() {}
