extern "C" void sub_140b78b30(void *);
struct Link {
    Link *next, *prev;
    ~Link() {
        prev->next = next;
        next->prev = prev;
        prev = this;
        next = this;
    }
};
struct sub_140b78050 : Link { ~sub_140b78050(); };
sub_140b78050::~sub_140b78050() { sub_140b78b30(this); }
