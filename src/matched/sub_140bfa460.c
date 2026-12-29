struct sub_140bf8590 {
    char data[0x18];
    sub_140bf8590(const sub_140bf8590 &);
    ~sub_140bf8590();
};
struct sub_140bfa460 : sub_140bf8590 {
    int value;
    sub_140bfa460(const sub_140bfa460 &);
};
sub_140bfa460::sub_140bfa460(const sub_140bfa460 &o) : sub_140bf8590(o), value(o.value) {}
