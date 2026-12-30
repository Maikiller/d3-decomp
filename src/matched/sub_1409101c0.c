extern "C" void sub_1404badf0(void *);
struct Owner {
    void *ptr;
    ~Owner() { if (ptr) sub_1404badf0(ptr); }
};
struct Callback {
    void (**table)(void *, int, int);
    char payload[0x18];
    ~Callback() { (*table)(payload, 0, 0); }
};
struct Member { void *head; Callback callback; Owner owner; };
struct sub_1409101c0 { void *prefix; Member member; ~sub_1409101c0(); };
sub_1409101c0::~sub_1409101c0() {}
