struct sub_140c14540 {
    sub_140c14540();
    ~sub_140c14540();
    void *data;
};
struct Owner {
    int count;
    sub_140c14540 field;
    Owner();
};
Owner::Owner() : count(0) {}
