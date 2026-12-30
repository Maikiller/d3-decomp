extern "C" void sub_140175470(void *, unsigned __int64) noexcept;
struct List;
extern "C" void sub_14083e690(List *, List *, void *);
struct List {
    char *head;
    ~List() {
        sub_14083e690(this, this, *(void **)(head + 8));
        sub_140175470(head, 0xb0);
    }
};
struct Set { List t; ~Set() {} };
struct sub_14083e9f0 { void *type; Set nodes; ~sub_14083e9f0(); };
sub_14083e9f0::~sub_14083e9f0() {}
