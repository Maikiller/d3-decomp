extern "C" void sub_140e3de50(void *);
struct Member {
    void *p;
    ~Member() {
        sub_140e3de50(p);
    }
};
struct sub_140e3e0c0 {
    Member a;
    void *fields[3];
    Member b;
    ~sub_140e3e0c0();
};
sub_140e3e0c0::~sub_140e3e0c0() {}
