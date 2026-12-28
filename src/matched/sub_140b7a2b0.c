extern "C" void sub_140b7f9f0(char *, void *);
struct sub_140b7a2b0 {
    char **owner;
    void **value;
    ~sub_140b7a2b0();
};
sub_140b7a2b0::~sub_140b7a2b0() {
    sub_140b7f9f0(*owner + 0x928, *value);
}
