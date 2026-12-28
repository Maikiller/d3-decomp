extern void sub_1404badf0(void *);
struct sub_1403253c0 { ~sub_1403253c0(); };
struct sub_140a61c90 : sub_1403253c0 {
    ~sub_140a61c90();
};

sub_140a61c90::~sub_140a61c90() {
    void *p = *(void **)((char *)this + 0x18);
    if (p)
        sub_1404badf0(p);
}
