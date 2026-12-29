struct sub_14017db80 { char data[0x18]; ~sub_14017db80(); };
struct sub_1408bbd20 : sub_14017db80 { sub_1408bbd20(); };
struct sub_1408b8e70 {
    void sub_140743240(const sub_14017db80 &);
    sub_1408b8e70();
};
sub_1408b8e70::sub_1408b8e70() {
    sub_140743240(sub_1408bbd20());
}
