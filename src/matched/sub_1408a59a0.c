extern "C" void sub_140eb68e0(void *), sub_140113400(void *), sub_140111f40(void *);
struct sub_1408a59a0 {
    void *value;
    ~sub_1408a59a0();
};
sub_1408a59a0::~sub_1408a59a0() {
    sub_140eb68e0(value);
    sub_140113400(value);
    sub_140111f40(value);
}
